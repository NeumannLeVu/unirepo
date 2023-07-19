"""Homework: implement five searching algortihm.
    1) BFS
    2) DFS
    3) random search
    4) greedy search
    5) a* search

   State space:
    Vertex: let all nodes be defined by location (a, b) and
            state (not visited, visited, start, target)
    Edge: pair of two vertexes, eg. {(a1, b1), (a2, b2)} in E
    example: (a1, b1, visited) {(a1, b1), (a2, b2)} (a2, b2, not visited)
             This means that we visited from (a1, b1) to (a2, b2). 
             The latter become visited. The already visited node, 
             cannot be visited again."""
# import libraries
import queue
import random
import re
import numpy as np

# permitted movements
MOVE_UP    = (-1, 0)
MOVE_DOWN  = ( 1, 0)
MOVE_RIGHT = ( 0, 1)
MOVE_LEFT  = ( 0,-1)

MOVES = [MOVE_UP,
         MOVE_RIGHT,
         MOVE_DOWN,
         MOVE_LEFT]

# extended movements, not in use currently
# MOVE_UP_RIGHT   = (-1, 1)
# MOVE_UP_LEFT    = (-1,-1)
# MOVE_DOWN_RIGHT = ( 1, 1)
# MOVE_DOWN_LEFT  = ( 1,-1)

# MOVES = [MOVE_UP,
#          MOVE_UP_RIGHT,
#          MOVE_RIGHT,
#          MOVE_DOWN_RIGHT,
#          MOVE_DOWN,
#          MOVE_DOWN_LEFT,
#          MOVE_LEFT,
#          MOVE_UP_LEFT]

# ansi text colors
BLACK   = "\u001b[30m"
RED     = "\u001b[31m"
GREEN   = "\u001b[32m"
YELLOW  = "\u001b[33m"
BLUE    = "\u001b[34m"
MAGENTA = "\u001b[35m"
CYAN    = "\u001b[36m"
WHITE   = "\u001b[37m"
RESET   = "\u001b[0m"

# ansi background colors
BACK_RED       = "\u001b[41m"
BACK_BLACK     = "\u001b[40m"
BACK_RED       = "\u001b[41m"
BACK_GREEN     = "\u001b[42m"
BACK_YELLOW    = "\u001b[43m"
BACK_BLUE      = "\u001b[44m"
BACK_MAGENTA   = "\u001b[45m"
BACK_CYAN      = "\u001b[46m"
BACK_WHITE     = "\u001b[107m"
BACK_GRAY      = "\u001b[47m"
BACK_DARK_GRAY = "\u001b[100m"

def get_file() -> str:
    """Read maze from file. Return string maze."""
    file_name = input("Enter file name:\n")
    with open(file_name, encoding="utf-8") as file:
        data = file.read()
    return data

def maze_dim(maze: list) -> tuple:
    """Get the maze dimensions by scanning list.
       The first n-1 numbers of "-1" define the
       number of matrix columns (size of one row)."""
    cols = 0
    for i in maze:
        if i == -1:
            cols += 1
        if i == 0:
            cols -= 1
            break
    rows = len(maze) / cols
    # check if the dimensions are integers
    if not rows.is_integer():
        raise Exception("The number of rows is not an integer!")
    rows = int(rows)
    return cols, rows

def get_maze() -> tuple:
    """Convert maze to np.array and 
       return it with intial positions."""
    data = get_file()
    maze = []
    for char in data:
        if char == "X":
            maze.append(-1)
        if char == " ":
            maze.append(0)
        if char not in [" ", "X", "\n"]:
            break
    cols, rows = maze_dim(maze)
    np_maze = np.array(maze).reshape(rows, cols)

    # extract numbers from string
    # https://www.geeksforgeeks.org/python-extract-numbers-from-string/
    positions = list(map(int, re.findall(r'\d+', data)))
    return np_maze, positions

def tuple_add(loc1: tuple, loc2: tuple) -> tuple:
    """Adding two locations (tuples) element-wise."""
    # https://www.geeksforgeeks.org/python-addition-of-tuples/
    return tuple(map(lambda i, j: i + j, loc1, loc2))

def reconstruct_path(maze: np.array, preds: list, start: tuple, target:tuple) -> None:
    """Reconstruct the path by tracking back from target to start"""
    curr_loc = target
    while preds[curr_loc] != start:
        maze[preds[curr_loc]] = -2
        curr_loc = preds[curr_loc]

def print_legend():
    """Print map details."""
    print("legend details:")
    print(f"{BACK_YELLOW}{BLACK}S{RESET} : starting field")
    print(f"{BACK_GREEN}{BLACK}E{RESET} : target field")
    print(f"{BACK_RED} {RESET} : wall")
    print(f"{BACK_WHITE} {RESET} : not visited field")
    print(f"{BACK_DARK_GRAY} {RESET} : visited field")
    print(f"{BACK_BLUE} {RESET} : chosen path")

def print_maze(maze: np.array, legend=False) -> None:
    """Print out the maze from np.array.
       +---------------------------------+
       |  0| not visited field           |
       | -1| wall                        |
       | -2| path                        |
       | -3| visited field               |
       | -5| target field                |
       | -6| starting field              |
       +---------------------------------+"""
    maze_out = ""
    for row in maze:
        for elem in row:
            if elem == 0:
                maze_out += f"{BACK_WHITE} {RESET}" # f" " 
            if elem == -1:
                maze_out += f"{BACK_RED} {RESET}" # f"X"
            if elem == -2:
                maze_out += f"{BACK_BLUE} {RESET}" # f"{RED}o{RESET}"
            if elem == -3:
                maze_out += f"{BACK_DARK_GRAY} {RESET}" # f"{YELLOW}#{RESET}"
            if elem == -5:
                maze_out += f"{BACK_GREEN}{BLACK}E{RESET}" # f"{MAGENTA}E{RESET}"
            if elem == -6:
                maze_out += f"{BACK_YELLOW}{BLACK}S{RESET}" # f"{GREEN}S{RESET}"
        maze_out += "\n"
    print(maze_out)
    if legend:
        print_legend()
        print("nodes expanded:", np.count_nonzero(maze == -3))
        print("path length:", np.count_nonzero(maze == -2))

def bfs(maze: np.array, start: tuple, target: tuple) -> None:
    """bfs algorithm: searching to width using queue.
       https://en.wikipedia.org/wiki/Breadth-first_search"""
    # np.array is mutable
    # don't need to copy in this implementation
    # as we don't use it later
    maze_n = maze.copy()
    q = queue.Queue()
    # predecessor dict
    preds = {start: start}

    maze_n[start] = -6
    q.put(start)
    while not q.empty():
        # print the algorithm decision making
        print_maze(maze_n)
        curr_loc = q.get()
        if curr_loc == target:
            maze_n[curr_loc] = -5
            break
        for move in MOVES:
            next_loc = tuple_add(curr_loc, move)
            # not visited field
            if maze_n[next_loc] == 0:
                maze_n[next_loc] = -3 # mark as visited
                preds[next_loc] = curr_loc
                q.put(next_loc)
    reconstruct_path(maze_n, preds, start, target)
    print_maze(maze_n, True)

def dfs(maze: np.array, start: tuple, target: tuple) -> None:
    """dfs algorithm: searching to depth using stack.
       https://en.wikipedia.org/wiki/Depth-first_search"""
    # np.array is mutable
    # don't need to copy in this implementation
    # as we don't use it later
    maze_n = maze.copy()
    s = queue.LifoQueue()
    preds = {start: start}

    maze_n[start] = -6
    s.put(start)
    while not s.empty():
        # print the algorithm decision making
        print_maze(maze_n)
        curr_loc = s.get()
        if curr_loc == target:
            maze_n[curr_loc] = -5
            break
        for move in MOVES:
            next_loc = tuple_add(curr_loc, move)
            # not visited field
            if maze_n[next_loc] == 0:
                maze_n[next_loc] = -3 # mark as visited
                preds[next_loc] = curr_loc
                s.put(next_loc)
    reconstruct_path(maze_n, preds, start, target)
    print_maze(maze_n, True)

def rands(maze: np.array, start: tuple, target: tuple) -> None:
    """random search: searching by random choosing available field."""
    # np.array is mutable
    # don't need to copy in this implementation
    # as we don't use it later
    maze_n = maze.copy()
    r = []
    preds = {start: start}

    maze_n[start] = -6
    r.append(start)
    while len(r) != 0:
        # print the algorithm decision making
        print_maze(maze_n)
        # choosing a random element from list
        # source: chat gpt
        curr_loc = r.pop(random.randrange(len(r)))
        if curr_loc == target:
            maze_n[curr_loc] = -5
            break
        for move in MOVES:
            next_loc = tuple_add(curr_loc, move)
            # not visited field
            if maze_n[next_loc] == 0:
                maze_n[next_loc] = -3 # mark as visited
                preds[next_loc] = curr_loc
                r.append(next_loc)
    reconstruct_path(maze_n, preds, start, target)
    print_maze(maze_n, True)

def manhattan_dist(loc1, loc2):
    """Compute manhattan distance between two locations."""
    return abs(loc1[0]-loc2[0]) + abs(loc1[1]-loc2[1])

class Field:
    """Field class having field location and
       manhattan distance from the target."""
    def __init__(self, loc, dist):
        self.loc = loc
        self.dist = dist

    def __lt__(self, other):
        return self.dist < other.dist

def greedy(maze: np.array, start: tuple, target: tuple) -> None:
    """greedy search: searching by evaluating neighbor field.
       The evaluation is equal to estimated distance from target.
       https://en.wikipedia.org/wiki/Greedy_algorithm"""
    # np.array is mutable
    # don't need to copy in this implementation
    # as we don't use it later
    maze_n = maze.copy()
    pq = queue.PriorityQueue()
    preds = {start: start}

    maze_n[start] = -6
    pq.put(Field(start, manhattan_dist(start, target)))
    while not pq.empty():
        # print the algorithm decision making
        print_maze(maze_n)
        sq = pq.get()
        if sq.loc == target:
            maze_n[sq.loc] = -5
            break
        for move in MOVES:
            next_loc = tuple_add(sq.loc, move)
            if maze_n[next_loc] == 0:
                # not visited field
                maze_n[next_loc] = -3 # mark as visited
                preds[next_loc] = sq.loc
                pq.put(Field(next_loc, manhattan_dist(next_loc, target)))
    reconstruct_path(maze_n, preds, start, target)
    print_maze(maze_n, True)

class FieldFX:
    """Field class having field location and
       distance from the start and evaluation
       equal to distance and estimation to target."""
    def __init__(self, loc, dist, val):
        self.loc = loc
        self.dist = dist
        self.val = val

    def __lt__(self, other):
        return self.dist < other.dist if self.val == other.val else self.val < other.val

def evaluate(path, neig, target):
    """Evaluation function. Value equal to
       distance + estimation to target"""
    estim = manhattan_dist(neig, target)
    return path + estim

def a_star(maze: np.array, start: tuple, target: tuple) -> None:
    """a* search: searching by evaluating neighbor field 
       with evaluation function.
       https://en.wikipedia.org/wiki/A*_search_algorithm"""
    # np.array is mutable
    # don't need to copy in this implementation
    # as we don't use it later
    maze_n = maze.copy()
    pq = queue.PriorityQueue()
    preds = {start: start}

    maze_n[start] = -6
    value = evaluate(0, start, target)
    pq.put(FieldFX(start, 0, value))
    while not pq.empty():
        # print the algorithm decision making
        print_maze(maze_n)
        curr = pq.get()
        if curr.loc == target:
            maze_n[curr.loc] = -5
            break
        for move in MOVES:
            next_loc = tuple_add(curr.loc, move)
            # we don't use relaxation, because each all nodes have equal edges
            if maze_n[next_loc] == 0:
                # not visited field
                maze_n[next_loc] = -3 # mark as visited
                preds[next_loc] = curr.loc
                dist = curr.dist + manhattan_dist(curr.loc, next_loc)
                value = evaluate(dist, next_loc, target)
                pq.put(FieldFX(next_loc, dist, value))
    reconstruct_path(maze_n, preds, start, target)
    print_maze(maze_n, True)

# dictionary of algorithm functions
ALGO = {"bfs"   : bfs,
        "dfs"   : dfs,
        "rands" : rands,
        "greedy": greedy,
        "a*"    : a_star}

def get_algo():
    """Read and return algorithm"""
    algo = input("Enter choosen algorithm [bfs, dfs, rands, greedy or a*]:\n")
    if algo not in ["bfs", "dfs", "rands", "greedy", "a*"]:
        print("Given algorithm not found!")
    return algo

def main():
    """main function"""
    maze, pos = get_maze()
    start = (pos[1], pos[0])
    target = (pos[3], pos[2])
    algo = get_algo()
    print("\n")
    ALGO[algo](maze, start, target)

main()
