import {execFileSync, spawnSync} from 'node:child_process'
import {mkdtempSync, rmSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join} from 'node:path'

export function observe() {
  const cc = process.env.CXX || ['g++','clang++','zig'].find(c => spawnSync(c,['--version']).status === 0)
  if (!cc) throw Error('Install a C++17 compiler. See README.')
  const dir = mkdtempSync(join(tmpdir(),'finch-'))
  try {
    const exe = join(dir,process.platform === 'win32' ? 'bench.exe' : 'bench')
    const args = /zig(\.exe)?$/i.test(cc) ? ['c++','-lc','-nostdlib++'] : []
    execFileSync(cc,[...args,'-std=c++17','tests/bench.cpp','-o',exe])
    return execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/).map(Number)
  } finally { rmSync(dir,{recursive:true,force:true}) }
}
