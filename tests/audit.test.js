import test from 'node:test'
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {observe} from './bench.js'

test('#701 physical and controller time agree when the motors stop', () => {
  const [a,b,,,elapsed,reported] = observe()
  assert.deepEqual([elapsed,reported],[1000,1000])
  assert.ok(['9,10','3,11'].includes([a,b].sort((x,y)=>x-y).join(',')))
  const sketch = readFileSync('firmware/line_follower.ino','utf8').replace(/\/\/.*$/gm,'')
  assert.doesNotMatch(sketch,/\bTCCR0B\s*[&|^+\-]?=/)
})

test('#702 product claims match the offline bench', () => {
  const readme = readFileSync('README.md','utf8')
  assert.doesNotMatch(readme,/\b(IoT|telemetry|PID|wireless)\b/i)
  assert.match(readme,/line.follow/i)
})
