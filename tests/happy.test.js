import test from 'node:test'
import assert from 'node:assert/strict'
import {observe} from './bench.js'
test('the sketch steers toward a line on the left', () => {
  const [, , left, right] = observe()
  assert.ok(right > left && left > 0 && right <= 255)
})
