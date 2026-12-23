"""Start StudyBuddy with one command; a C++ compiler is optional."""
from __future__ import annotations
import os
import shutil
import socket
import subprocess
import sys
import webbrowser
from pathlib import Path
from http.server import ThreadingHTTPServer

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT / 'cpp' / 'studybuddy.cpp'
BINARY = ROOT / 'cpp' / ('studybuddy.exe' if os.name == 'nt' else 'studybuddy')
HOST, PORT = '127.0.0.1', 8000


def compile_engine() -> bool:
    compiler = next((shutil.which(x) for x in ('g++', 'clang++') if shutil.which(x)), None)
    if not compiler:
        print('[1/2] C++ compiler not detected. Starting built-in mode (no extra setup needed).')
        print('      The website and its study, quiz, flashcard, search and sorting features will still work.')
        print('      Install g++ later if you want the DSA API to execute the included C++ engine.')
        return False
    needs_build = not BINARY.exists() or BINARY.stat().st_mtime < SOURCE.stat().st_mtime
    if needs_build:
        print(f'[1/2] Compiling C++ engine with {Path(compiler).name}...')
        try:
            subprocess.run([compiler, '-std=c++17', '-O2', str(SOURCE), '-o', str(BINARY)], cwd=ROOT, check=True)
        except subprocess.CalledProcessError:
            print('WARNING: C++ compilation failed. StudyBuddy will start in built-in mode instead.')
            return False
    else:
        print('[1/2] C++ engine is already compiled.')
    return True


def main() -> None:
    os.chdir(ROOT)
    use_cpp = compile_engine()
    if use_cpp:
        print('[INFO] C++ engine enabled.')
    else:
        # Remove a stale binary that could have been built for another platform.
        if BINARY.exists():
            try: BINARY.unlink()
            except OSError: pass
        print('[INFO] Built-in fallback enabled; no C++ compiler is required to run the app.')

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        if sock.connect_ex((HOST, PORT)) == 0:
            print(f'\nStudyBuddy is already running at http://{HOST}:{PORT}')
            webbrowser.open(f'http://{HOST}:{PORT}')
            return

    import server
    print(f'\n[2/2] Starting StudyBuddy at http://{HOST}:{PORT}')
    print('Keep this terminal open. Press Ctrl+C to stop StudyBuddy.\n')
    httpd = ThreadingHTTPServer((HOST, PORT), server.Handler)
    try:
        from threading import Timer
        Timer(0.8, lambda: webbrowser.open(f'http://{HOST}:{PORT}')).start()
        httpd.serve_forever()
    except KeyboardInterrupt:
        print('\nStudyBuddy stopped.')
    finally:
        httpd.server_close()


if __name__ == '__main__':
    main()
