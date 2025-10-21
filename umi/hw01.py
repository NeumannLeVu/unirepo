import argparse
import random
import heapq
from shapely.geometry import LineString, Point, Polygon

import matplotlib.pyplot as plt

def euc_distance(p1, p2):
    return ((p1[0] - p2[0]) ** 2 + (p1[1] - p2[1]) ** 2) ** 0.5

class Obstacle:
    def __init__(self, coords):
        self.coords = coords
        self.polygon = Polygon(coords)
    
    def segment_in_or_through_polygon(self, p1, p2, include_boundary=False):
        if p1 == p2:
            return False

        segment = LineString([p1, p2])
        hit = segment.within(self.polygon) or segment.crosses(self.polygon)
        if include_boundary:
            return hit or segment.touches(self.polygon)
        return hit

    def intersection(self, p1, p2):
        line = LineString([p1, p2])
        n_vertices = len(self.coords)
        closest_inter, v1, v2 = p2, None, None
        is_corner = False

        for i in range(n_vertices):
            pa, pb = self.coords[i], self.coords[(i + 1) % n_vertices]
            edge = LineString([pa, pb])
            inter = line.intersection(edge)

            if (not inter.is_empty) and (inter.geom_type == "Point"):
                inter = (inter.x, inter.y)
                if (closest_inter is None) or (euc_distance(p1, inter) < euc_distance(p1, closest_inter)):
                    closest_inter = inter
                    if pa != closest_inter:
                        v1 = pa
                    else:
                        v1 = self.coords[(i - 1) % n_vertices]
                        is_corner = True
                    if pb != closest_inter:
                        v2 = pb
                    else:
                        v2 = self.coords[(i + 2) % n_vertices]
                        is_corner = True

        if is_corner:
            cclosest_inter = None
            line = LineString([closest_inter, p2])
            for i in range(n_vertices):
                pa, pb = self.coords[i], self.coords[(i + 1) % n_vertices]
                if pa == closest_inter or pb == closest_inter:
                    continue
                edge = LineString([pa, pb])
                inter = edge.intersection(line)
                if (not inter.is_empty) and (inter.geom_type == "Point"):
                    inter = (inter.x, inter.y)
                    if (cclosest_inter is None) or (euc_distance(closest_inter, inter) < euc_distance(closest_inter, cclosest_inter)):
                        cclosest_inter = inter
            if not self.segment_in_or_through_polygon(closest_inter, cclosest_inter):
                return closest_inter, cclosest_inter, cclosest_inter

        return closest_inter, v1, v2

class Map:
    def __init__(self, size=100, start=None, end=None, obstacles=None):
        self.size = size
        self.obstacles = [Obstacle(obs) for obs in obstacles] if obstacles else self.generate_obstacles()
        self.start = start or self.generate_rand_pt()
        self.end = end or self.generate_rand_pt()

    def generate_rand_pt(self):
        generate = True
        while generate:
            x = random.uniform(0, self.size)
            y = random.uniform(0, self.size)
            if not any(obs.polygon.contains(Point(x, y)) for obs in self.obstacles):
                generate = False
        return (x, y)

    def generate_obstacles(self, nobstacles=5):
        pass

    def create_clique(self):
        vertices = {self.start, self.end}
        for obs in self.obstacles:
            vertices.update(set(obs.coords))

        uertices = vertices.copy()
        edges = {}

        for v in vertices:
            uertices.remove(v)
            for u in uertices:
                if not any(obs.segment_in_or_through_polygon(v, u) for obs in self.obstacles):
                    edges[(v, u)] = euc_distance(v, u)
        return edges

def reconstruct_path(parents, start, end):
    path = []
    current = end
    while current != start:
        path.append(current)
        current = parents.get(current)
        if current is None:
            return []  # No path found
    path.append(start)
    path.reverse()
    return path

class RRTSolver:
    def __init__(self, map_instance):
        self.map_instance = map_instance
        self.start = map_instance.start
        self.end = map_instance.end
        self.generated_pts = {}
        self.path = None
        self.vertices = set()

    def solve(self, step_size=1, max_iter=5000):
        self.vertices.add(self.start)
        edges = []
        parents = {}

        for _ in range(max_iter):
            rand = self.map_instance.generate_rand_pt()
            nearest = self.find_nearest(rand)
            candidate = self.steer_towards(nearest, rand, step_size)

            if self.obstacle_free(nearest, candidate):
                self.vertices.add(candidate)
                edges.append((nearest, candidate))
                parents[candidate] = nearest
                if euc_distance(candidate, self.map_instance.end) < step_size:
                    parents[self.map_instance.end] = candidate
                    self.path = reconstruct_path(parents, self.start, self.end)
                    return self.path, edges

        return None, None

    def find_nearest(self, point):
        return min(self.vertices, key=lambda p: euc_distance(p, point))

    def steer_towards(self, p1, p2, step_size):
        vector = (p2[0] - p1[0], p2[1] - p1[1])
        length = euc_distance(p1, p2)
        if length == 0:
            return p1
        norm_vector = (vector[0] / length, vector[1] / length)
        return (p1[0] + norm_vector[0] * step_size, p1[1] + norm_vector[1] * step_size)

    def obstacle_free(self, p1, p2):
        for obs in self.map_instance.obstacles:
            if obs.segment_in_or_through_polygon(p1, p2):
                return False
        return True

class BUGSolver:
    def __init__(self, map_instance):
        self.map_instance = map_instance
        self.start = map_instance.start
        self.end = map_instance.end
        self.path = None
        self.visited = set()

    def solve(self):
        current = self.start
        self.path = [current]
        self.visited.add(current)

        while current != self.end:
            inter, current = self.towards_end(current)
            if inter and current != inter:
                self.path.append(inter)
                self.visited.add(inter)
            self.path.append(current)
            self.visited.add(current)

        return self.path, None

    def heuristic(self, inter, edge_pt1, edge_pt2):
        dist1 = euc_distance(inter, edge_pt1) + euc_distance(edge_pt1, self.end)
        dist2 = euc_distance(inter, edge_pt2) + euc_distance(edge_pt2, self.end)
        return edge_pt1 if dist1 < dist2 else edge_pt2

    def towards_end(self, p1):
        inter_pt = None
        next_pt = self.end

        for obs in self.map_instance.obstacles:
            if obs.segment_in_or_through_polygon(p1, self.end):
                inter, edge_pt1, edge_pt2 = obs.intersection(p1, self.end)
                # obs.in_corner
                new_pt = self.heuristic(inter, edge_pt1, edge_pt2)
                if inter_pt is None or euc_distance(p1, inter) < euc_distance(p1, inter_pt):
                    inter_pt = inter
                    next_pt = new_pt
        print("inter_pt:", inter_pt, "next_pt:", next_pt)
        return inter_pt, next_pt

class OptimalSolver:
    def __init__(self, map_instance):
        self.map_instance = map_instance
        self.start = map_instance.start
        self.end = map_instance.end
        self.path = None

    def solve(self):
        clique = self.map_instance.create_clique()
        self.path = self.dijkstra(clique)
        return self.path, clique

    def dijkstra(self, edges):
        start = self.start
        end = self.end
        queue = [(0, start)]
        distances = {start: 0}
        parents = {start: None}
        while queue:
            current_distance, current_vertex = heapq.heappop(queue)
            if current_vertex == end:
                break
            for (u, v), weight in edges.items():
                if u == current_vertex or v == current_vertex:
                    neighbor = v if u == current_vertex else u
                    distance = current_distance + weight
                    if neighbor not in distances or distance < distances[neighbor]:
                        distances[neighbor] = distance
                        parents[neighbor] = current_vertex
                        heapq.heappush(queue, (distance, neighbor))
        return reconstruct_path(parents, start, end)

class Plotter:
    def __init__(self, map_instance):
        self.map_instance = map_instance

    def plot(self, path=None, edges=None):
        plt.ion()
        _, ax = plt.subplots(figsize=(10, 10))
        ax.set_xlim(0, self.map_instance.size)
        ax.set_ylim(0, self.map_instance.size)
        ax.set_aspect('equal')

        # --- Draw obstacles ---
        for obs in self.map_instance.obstacles:
            x, y = obs.polygon.exterior.xy
            ax.fill(x, y, color="gray", alpha=0.6, zorder=1)

        # --- Draw start and end points ---
        ax.scatter(*self.map_instance.start, color="green", s=50, zorder=2, label="Start")
        ax.scatter(*self.map_instance.end, color="red", s=50, zorder=2, label="End")
        ax.legend()

        plt.draw()
        plt.pause(0.5)

        if edges:
            for edge in edges:
                x, y = zip(*edge)
                ax.plot(x, y, "b--", linewidth=1, zorder=2)
                plt.pause(0.1)  # short pause between edges

        if path:
            for i in range(1, len(path)):
                x_prev, y_prev = path[i-1]
                x_curr, y_curr = path[i]
                ax.plot([x_prev, x_curr], [y_prev, y_curr], "r-", linewidth=2, zorder=3)
                plt.pause(0.1)

        plt.ioff()
        plt.show()

class Test01:
    def __init__(self, seed = None):
        random.seed(seed)

        map_size = 100
        starting_pt = (25, 20)
        ending_pt = (75, 80)
        obstacles = [
            [(10,30), (5,60), (45,15)],
            [(30,60), (15,70), (35,90)],
            [(40,40), (60,40), (60,50), (80,50), (80,70), (60,70), (60,90), (40,90)],
            [(70,40), (55,25), (70,5), (90,25)],
        ]

        self.gmap = Map(size=map_size, start=starting_pt, end=ending_pt, obstacles=obstacles)

    def test_rrt(self, max_iter=5000):
        print("Running RRT...")

        rrt_solver = RRTSolver(self.gmap)
        path, edges = rrt_solver.solve(step_size=10, max_iter=max_iter)
        print("RRT Path:", path)
        return path, edges

    def test_bug(self):
        print("Running BUG...")

        bug_solver = BUGSolver(self.gmap)
        path, _ = bug_solver.solve()
        print("BUG Path:", path)
        return path, None

    def test_optimal(self):
        print("Running Optimal...")

        optimal_solver = OptimalSolver(self.gmap)
        path, clique = optimal_solver.solve()
        print("Optimal Path:", path)
        return path, clique

def main(args):
    if args.seed is not None:
        random.seed(args.seed)
    
    if args.test == '01':
        test = Test01(seed=args.seed)
        if args.solver == 'rrt':
            path, edges = test.test_rrt(max_iter=args.max_iter)
        elif args.solver == 'bug':
            path, edges = test.test_bug()
        elif args.solver == 'optimal':
            path, edges = test.test_optimal()
        else:
            raise ValueError("Unknown solver selected.")

        plotter = Plotter(test.gmap)
        plotter.plot(path, edges)
    else:
        print("No test selected.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Pathfinding Algorithms Visualization")
    parser.add_argument('--solver', type=str, choices=['rrt', 'bug', 'optimal'], default='optimal', help='Select the solver to run')
    parser.add_argument('--max_iter', type=int, default=5000, help='Maximum iterations for RRT solver')
    parser.add_argument('--step_size', type=float, default=10, help='Step size for RRT solver')
    parser.add_argument('--seed', type=int, default=None, help='Random seed for reproducibility')
    parser.add_argument('--test', type=str, choices=['01', 'None'], default=None, help='Select the test to run')
    parser.add_argument('--start', type=float, nargs=2, default=(25., 20.), help='Start coordinates as "x,y"')
    parser.add_argument('--end', type=float, nargs=2, default=(75., 80.), help='End coordinates as "x,y"')
    args = parser.parse_args()

    main(args)
