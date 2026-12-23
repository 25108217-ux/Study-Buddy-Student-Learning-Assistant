"""StudyBuddy local web server with a C++ engine and a Python fallback."""
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from urllib.parse import urlparse, parse_qs
from pathlib import Path
import subprocess
import json
import os

ROOT = Path(__file__).resolve().parent
BIN = ROOT / 'cpp' / ('studybuddy.exe' if os.name == 'nt' else 'studybuddy')

TOPICS = [
    'C++ Programming Environment', 'Primitive Data Types', 'Bubble Sort',
    'Selection Sort', 'Insertion Sort', 'Merge Sort', 'Quick Sort', 'Arrays',
    'Singly Linked List', 'Doubly Linked List', 'Stack', 'Recursion', 'Queue',
    'Binary Trees', 'Tree Traversal', 'Linear Search', 'AVL Trees', 'Heap Sort',
    'Hash Tables', 'Graphs', 'Breadth First Search', 'Depth First Search',
    'Dijkstra Algorithm', 'Bellman-Ford Algorithm'
]


def python_demo(topic: str) -> str:
    t = topic.lower()
    if 'array' in t:
        return 'Array example: int values[5] = {12, 7, 19, 3, 10};\nIndex access values[2] = 19. A 2D array stores rows and columns, e.g. int grid[2][3].'
    if 'bubble' in t:
        return 'Bubble Sort repeatedly compares adjacent values and swaps them when out of order. After each pass, the largest remaining value moves to the end. Time: O(n^2), space: O(1).'
    if 'selection' in t:
        return 'Selection Sort repeatedly finds the minimum element in the unsorted part and places it at the front. Time: O(n^2), space: O(1).'
    if 'insertion' in t:
        return 'Insertion Sort grows a sorted prefix by shifting larger values right and inserting the current value. Best: O(n), average/worst: O(n^2).'
    if 'merge' in t:
        return 'Merge Sort divides the array into halves, recursively sorts them, then merges sorted halves. Time: O(n log n), extra space: O(n).'
    if 'quick' in t:
        return 'Quick Sort selects a pivot, partitions values around it, then recursively sorts both partitions. Average: O(n log n); worst: O(n^2).'
    if 'linked' in t:
        return 'Singly linked list after insertAfterValue(10, 15): 10 -> 15 -> 20 -> 30\nDoubly linked nodes also keep a previous pointer. Traversal follows next/previous links.'
    if 'stack' in t:
        return 'Stack follows LIFO (Last In, First Out). Push adds at the top; pop removes the top. Array and linked-list implementations are possible. Example: push(10), push(20), pop() removes 20.'
    if 'recursion' in t:
        return 'Recursion: a function calls itself and must have a base case. factorial(5) = 5×4×3×2×1 = 120. This is non-tail recursion because multiplication remains after the recursive call. Tail recursion performs the recursive call as its final operation.'
    if 'queue' in t:
        return 'Queue follows FIFO (First In, First Out). enqueue inserts at rear; dequeue removes from front. Circular queues reuse free array positions; deque supports both ends; priority queues remove by priority.'
    if 'tree' in t:
        return 'Binary tree traversals (sample tree):\nInorder: 2 4 6 8 10 12 14\nPreorder: 8 4 2 6 12 10 14\nPostorder: 2 6 4 10 14 12 8\nLevel order: 8 4 12 2 6 10 14'
    if 'avl' in t:
        return 'AVL tree is a self-balancing BST. Balance factor = height(left) − height(right), allowed values −1, 0, +1. LL uses right rotation; RR uses left rotation; LR uses left then right; RL uses right then left.'
    if 'heap' in t:
        return 'A max-heap keeps the largest key at the root; a min-heap keeps the smallest. Heap deletion replaces root with last item and heapifies. Heap Sort builds a max-heap then repeatedly extracts the maximum. Time: O(n log n).'
    if 'hash' in t:
        return 'A hash function maps a key to a table index. Collisions can be handled by chaining (linked lists) or open addressing (linear/quadratic probing, double hashing). Good distribution reduces collisions.'
    if any(x in t for x in ('graph', 'bfs', 'dfs', 'dijkstra', 'bellman')):
        return 'Graph adjacency list: 0:{1,2}, 1:{0,3}, 2:{0,3}, 3:{1,2,4}, 4:{3}\nBFS from 0: 0 1 2 3 4\nDFS from 0: 0 1 3 2 4\nDijkstra distances from A: A=0, B=4, C=2, D=5\nBellman-Ford relaxes every edge V−1 times and can detect negative cycles.'
    if 'primitive' in t or 'data type' in t:
        return 'C++ primitive types include int for whole numbers, float and double for decimals, char for a character, bool for true/false, and void for no value.'
    return 'A C++ program is written in a source file, compiled into machine code, and then executed. A basic program uses headers, main(), statements and a return value.'


def python_sort(algorithm: str, values: list[int]) -> list[int]:
    a = values[:]
    alg = algorithm.lower()
    if alg == 'bubble':
        for i in range(len(a)):
            for j in range(0, len(a) - i - 1):
                if a[j] > a[j + 1]: a[j], a[j + 1] = a[j + 1], a[j]
    elif alg == 'selection':
        for i in range(len(a)):
            m = min(range(i, len(a)), key=a.__getitem__)
            a[i], a[m] = a[m], a[i]
    elif alg == 'insertion':
        for i in range(1, len(a)):
            x, j = a[i], i - 1
            while j >= 0 and a[j] > x: a[j + 1] = a[j]; j -= 1
            a[j + 1] = x
    elif alg == 'merge':
        if len(a) > 1:
            mid = len(a) // 2
            left, right = python_sort('merge', a[:mid]), python_sort('merge', a[mid:])
            a = []
            while left and right: a.append(left.pop(0) if left[0] <= right[0] else right.pop(0))
            a.extend(left); a.extend(right)
    elif alg == 'quick':
        if len(a) > 1:
            pivot = a[-1]
            left = [x for x in a[:-1] if x <= pivot]
            right = [x for x in a[:-1] if x > pivot]
            a = python_sort('quick', left) + [pivot] + python_sort('quick', right)
    else:
        raise ValueError('Unknown sorting algorithm.')
    return a


def run_engine(op: str, args: list[str]) -> dict:
    """Use the compiled C++ engine when present; otherwise use the built-in fallback."""
    if BIN.exists():
        p = subprocess.run([str(BIN), op, *args], capture_output=True, text=True, timeout=5, cwd=str(ROOT))
        if p.stdout:
            try: return json.loads(p.stdout)
            except json.JSONDecodeError: pass
        return {'result': p.stderr or 'C++ engine returned no output.'}
    if op == 'demo':
        return {'result': python_demo(' '.join(args))}
    if op == 'search':
        query = ' '.join(args).lower().strip()
        matches = [name for name in TOPICS if query in name.lower()]
        return {'result': '\n'.join('• ' + name for name in matches) if matches else 'No matching topic found. Try a broader keyword.'}
    if op == 'sort':
        if len(args) < 2: return {'result': 'Enter an algorithm and numbers.'}
        numbers = [int(x) for x in args[1:]]
        sorted_values = python_sort(args[0], numbers)
        return {'result': 'Sorted output: ' + ', '.join(map(str, sorted_values))}
    return {'result': 'Unknown operation.'}


class Handler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(ROOT / 'static'), **kwargs)

    def log_message(self, fmt, *args):
        print('[StudyBuddy]', fmt % args)

    def do_GET(self):
        u = urlparse(self.path)
        if u.path.startswith('/api/'):
            params = parse_qs(u.query)
            op = u.path.rsplit('/', 1)[-1]
            try:
                if op == 'demo':
                    data = run_engine('demo', [params.get('topic', ['overview'])[0] or 'overview'])
                elif op == 'search':
                    data = run_engine('search', [params.get('query', [''])[0]])
                elif op == 'sort':
                    algorithm = params.get('algorithm', ['bubble'])[0] or 'bubble'
                    raw = params.get('numbers', [''])[0]
                    try:
                        numbers = [str(int(x.strip())) for x in raw.split(',') if x.strip()]
                    except ValueError:
                        return self.send_json({'error': 'Enter whole numbers separated by commas.'}, 400)
                    if len(numbers) > 100:
                        return self.send_json({'error': 'Please use at most 100 numbers.'}, 400)
                    data = run_engine('sort', [algorithm, *numbers])
                else:
                    return self.send_json({'error': 'Unknown API endpoint.'}, 404)
                return self.send_json(data)
            except Exception as exc:
                return self.send_json({'error': str(exc)}, 500)
        if u.path == '/': self.path = '/index.html'
        return super().do_GET()

    def send_json(self, data, status=200):
        body = json.dumps(data).encode()
        self.send_response(status)
        self.send_header('Content-Type', 'application/json; charset=utf-8')
        self.send_header('Content-Length', str(len(body)))
        self.send_header('Access-Control-Allow-Origin', '*')
        self.end_headers()
        self.wfile.write(body)


if __name__ == '__main__':
    print('StudyBuddy is running at http://127.0.0.1:8000')
    ThreadingHTTPServer(('127.0.0.1', 8000), Handler).serve_forever()
