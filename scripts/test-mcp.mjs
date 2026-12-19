// node scripts/test-mcp.mjs <binary> [--capture]
// The optional live test captures only the first 64x48 pixels and writes no image.
import { spawn } from 'node:child_process';
import { createInterface } from 'node:readline';
import assert from 'node:assert/strict';

const executable = process.argv[2];
assert(executable, 'Expected binary path');
const server = spawn(executable, ['mcp'], { windowsHide: true, stdio: ['pipe', 'pipe', 'inherit'] });
const stream = createInterface({ input: server.stdout })[Symbol.asyncIterator]();
const timeout = setTimeout(() => server.kill(), 30000);
const send = (payload) => server.stdin.write(JSON.stringify({jsonrpc:'2.0', ...payload}) + '\n');
async function request(id, method, params) {
    send({id, method, params});
    const reply = JSON.parse((await stream.next()).value);
    assert.equal(reply.jsonrpc, '2.0');
    assert.equal(reply.id, id);
    return reply;
}
try {
    const init = await request(0, 'initialize', {
        protocolVersion:'2025-11-25', clientInfo:{ name:'SnipLite test', version:'1.0' }, capabilities:{},
    });
    assert.equal(init.result.protocolVersion, '2025-11-25');
    assert(init.result.capabilities.tools);
    send({method:'notifications/initialized'});
    assert.deepEqual((await request('a"b', 'ping')).result, {});
    const list = await request(1, 'tools/list');
    const tools = new Set(list.result.tools.map(t => t.name));
    assert.equal(tools.size, list.result.tools.length);
    for (const key of ['status','capture','edit','record','pins','ocr','select','draw','export']) assert(tools.has('sniplite_' + key));
    const invalid = await request(2, 'tools/call', {name:'sniplite_capture',arguments:{extra:'bad'}});
    assert.equal(invalid.error.code, -32602);
    const malformed = await request('bad-rect', 'tools/call', {name:'sniplite_select',arguments:{rect:'-h'}});
    assert.equal(malformed.error.code, -32602);
    if (process.argv.includes('--capture')) {
        const result = await request(3, 'tools/call', {name:'sniplite_capture', arguments:{rect:'0,0,64,48'}});
        assert.equal(result.result.isError, false, result.result.content[0].text);
        const image = result.result.content.find(c => c.type === 'image');
        assert.equal(image.mimeType, 'image/png');
        const bytes = Buffer.from(image.data,'base64');
        assert.equal(bytes.readUInt32BE(0), 0x89504e47);
        assert.equal(bytes.readUInt32BE(16), 64);
        assert.equal(bytes.readUInt32BE(20), 48);
    }
    const status = await request(4, 'tools/call', {name:'sniplite_status'});
    assert.equal(status.result.isError, false);
    const state = JSON.parse(status.result.content[0].text);
    assert.equal(typeof state.running,'boolean');
    console.log('MCP passed', { tools: tools.size, running: state.running, capture: process.argv.includes('--capture') });
} finally {
    server.stdin.end();
    timeout.unref();
}
