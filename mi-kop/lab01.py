# 10 sets of random items for knapsack problem
# try brute-force and heuristic (ratio - value/weight)

from itertools import product
import random
import time
import numpy as np

# def brute_force_knapsack(items, max_weight):
#     """Generate all valid combinations using iterative approach with pruning"""
#     n = len(items)
#     weights = np.array([item[0] for item in items])
#     values = np.array([item[1] for item in items])
#     results = []

#     # print(f"items: {items}")

#     def backtrack(idx, current_combo, current_weight):
#         if idx == n:
#             results.append(current_combo.copy())
#             return

#         # Try all possible quantities for current item
#         max_qty = (max_weight - current_weight) // weights[idx]
#         for qty in range(max_qty + 1):
#             current_combo[idx] = qty
#             backtrack(idx + 1, current_combo, current_weight + weights[idx] * qty)
#             current_combo[idx] = 0  # reset for next iteration

#     backtrack(0, [0] * n, 0)

#     scores = np.array(results) * values
#     scores = np.sum(scores, axis=1)
#     return results, scores

def brute_force_knapsack(items, max_weight):
    n = len(items)

    best_score = 0
    best_results = None
    for combo in product([0, 1], repeat=n):
        total_weight = sum(combo[i] * items[i][0] for i in range(n))
        if total_weight > max_weight:
            continue
        score = sum(combo[i] * items[i][1] for i in range(n))
        if score > best_score:
            best_score = score
            best_results = combo

    return best_results, best_score

def heuristic_knapsack(items, max_weight):
    """Greedy approach based on value-to-weight ratio"""
    items_based = sorted(items, key=lambda x: x[1]/x[0], reverse=True)

    results = np.zeros(len(items), dtype=int)
    current_weight = 0

    for i, item in enumerate(items_based):
        current_weight += item[0]
        if current_weight > max_weight:
            break
        results[i] = 1

    scores = np.array(results) * np.array([item[1] for item in items_based])
    scores = np.sum(scores)
    results = results.tolist()
    results = [results[items.index(item)] for item in items]
    return results, scores

def main():
    seed = 0xdeadd00de
    random.seed(seed)
    # random.seed()

    n_instances = 10
    m_weight = 20 # max weight
    n_items = 8 # number of items
    instances = [[(random.randint(1, 10), random.randint(5, 50)) for _ in range(n_items)] for _ in range(1, n_instances + 1)]

    bf_time = 0
    h_time = 0
    acc = 0

    for i, items in enumerate(instances, 1):
        print(f"Instance {i}: items = {items}")
        print()

        start = time.time()
        bf_results, bf_score = brute_force_knapsack(items, m_weight)
        bf_time += time.time() - start
        print("Brute-force")
        print(f"  max value: {bf_score}")
        print(f"  best combination: {bf_results}")

        print()

        start = time.time()
        h_results, h_score = heuristic_knapsack(items, m_weight)
        h_time = time.time() - start

        print("Heuristic")
        print(f"  max value: {h_score}")
        print(f"  best combination: {h_results}")

        print("=" * 50)

        acc += 1 - ((bf_score - h_score) / bf_score)

    print(f"total accuracy: {acc / n_instances}")

if __name__ == "__main__":
    main()
