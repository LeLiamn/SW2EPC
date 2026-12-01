"""pc_release.py [--install UPP_DIR] : puts the PC build (build/pc/sw2epc.exe, from tools/pc_build.py)
into a port folder the UPP launcher installs: build/release/sw2epc/ with the executable, the MinGW
thread DLL next to it and an upp-port.json naming the version (the git commit). With --install,
also runs UPP's `upp-cli install-port sw2e <folder>` from UPP_DIR/build/release/bin, which copies
the folder into that launcher's ports/sw2e/.

No game file goes into the folder: the port reads the player's own disc image.
"""
import json
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    exe = os.path.join(ROOT, 'build', 'pc', 'sw2epc.exe')
    if not os.path.exists(exe):
        sys.exit('build/pc/sw2epc.exe is missing: run tools/pc_build.py first')
    out = os.path.join(ROOT, 'build', 'release', 'sw2epc')
    os.makedirs(out, exist_ok=True)
    shutil.copy2(exe, out)
    dll = os.path.join(ROOT, 'build', 'pc', 'libwinpthread-1.dll')
    if os.path.exists(dll):
        shutil.copy2(dll, out)
    try:
        rev = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=ROOT, capture_output=True,
                             text=True).stdout.strip()
    except OSError:
        rev = ''
    version = '0.0-dev' + ('+' + rev if rev else '')
    with open(os.path.join(out, 'upp-port.json'), 'w', encoding='utf-8') as f:
        json.dump({'game': 'sw2e', 'name': 'SW2EPC', 'version': version}, f, indent=2)
        f.write('\n')
    print('port folder:', out, '(version %s)' % version)
    if '--install' in sys.argv:
        upp = sys.argv[sys.argv.index('--install') + 1]
        cli = os.path.join(upp, 'build', 'release', 'bin', 'upp-cli.exe')
        r = subprocess.run([cli, 'install-port', 'sw2e', out], capture_output=True, text=True)
        print(r.stdout + r.stderr)
        if r.returncode != 0:
            sys.exit(r.returncode)


if __name__ == '__main__':
    main()
