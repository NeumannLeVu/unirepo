"""
@author: Le Vu Nemann
@project: source code for algorithms to solve constrained optimizations
@description: implement functions for NSGA-II and Stochastic Ranking method from the course
https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/hw/hw2 on CTU FEE.
@last_update: 01.12.2023
"""

from collections import defaultdict
import random
import matplotlib.pyplot as plt
import numpy as np


# ================================================================================= #
# Decorator
# ================================================================================= #
def chromosomes_decorator(func):
    def wrapper(*args):
        if all(isinstance(item, np.ndarray) for item in args[0]):
            return [func(chromosome, *args[1:]) for chromosome in args[0]]
        else:
            return func(*args)
    return wrapper

# ================================================================================= #
# Stochastic Ranking method
# source: https://cw.fel.cvut.cz/wiki/_media/courses/a0m33eoa/lectures/eoa08_constraints_slides.pdf
# Stochastic ranking realization: Bubble-sort-like procedure.
# When comparing two solutions xi and xj:
#   * if both solutions are feasible, compare their objective values f(xi) and f(xj)
#   * if at least one solution is infeasible
#     *  with probability Pf compare their objective values f(xi) and f(xj)
#     *  with probability 1−Pf compare their penalty values V(xi) and V(xj)
# ================================================================================= #
def stochastic_ranking(xs, obj_f, probf=0.4):
    xs_obj = {x: obj_f(x) for x in xs}
    obj_list = [(x, val[0], val[1]) for x, val in xs_obj.items()]

    for _ in range(len(obj_list)):
        n_swap = 0
        for j in range(len(obj_list)-1):
            pf = np.random.uniform(0.0, 1.0)
            if (obj_list[j][2] == obj_list[j+1][2] == 0) or (pf < probf):
                if obj_list[j][1] > obj_list[j+1][1]:
                    obj_list[j], obj_list[j+1] = obj_list[j+1], obj_list[j]
                    n_swap +=1
            else:
                if obj_list[j][2] > obj_list[j+1][2]:
                    obj_list[j], obj_list[j+1] = obj_list[j+1], obj_list[j]
                    n_swap +=1
        if n_swap == 0:
            break
    return [x[0] for x in obj_list], xs_obj[obj_list[0][0]]

# ================================================================================= #
# NSGA-II algorithm
# source: https://ieeexplore.ieee.org/document/996017
# Based on the idea that the constrained optimization problem can be cast as
# a bi-objective optimization one with the following two optimization objectives:
#     * the original objective function,
#     * sum of all constraint violations.
# Both objectives to be minimized.
# ================================================================================= #
def nsga_ii(xs, obj_f, use_norm=True):
    xs_obj = {x: obj_f(x) for x in xs}
    # count the number of objective values
    n_obj = len(random.choice(list(xs_obj.values())))
    norm = min_max(xs_obj, n_obj) if use_norm else [1 for _ in range(n_obj)]

    # compute ranks and crowding distance
    fronts, ranks = fast_nondominated_sort(xs_obj)
    crowd_dist = {}
    for front in fronts.values():
        crowd_dist.update(crowding_distance_assignment(front, xs_obj, n_obj, norm))

    # sort
    perf_ind = combine_dict(ranks, crowd_dist)
    obj_list = nsga_ii_sort(perf_ind)
    return obj_list, xs_obj[obj_list[0]]

def fast_nondominated_sort(xs_obj):
    domination_relation = {}
    fronts, ranks = defaultdict(set), {}
    curr_front = set()
    front_idx = 0

    # compute all element dominant relations
    for x in xs_obj:
        dominated_by_x = set()
        dominated_by_y_cnt = 0
        for y in xs_obj:
            if x_dominates_y(xs_obj[x], xs_obj[y]):
                dominated_by_x.add(y)
            elif x_dominates_y(xs_obj[y], xs_obj[x]):
                dominated_by_y_cnt += 1
        domination_relation[x] = [dominated_by_y_cnt, dominated_by_x]
        if dominated_by_y_cnt == 0:
            curr_front.add(x)

    # add solutions to their respective fronts
    # assign front to a solution
    while curr_front:
        next_front = set()
        for x in curr_front:
            fronts[front_idx].add(x)
            ranks[x] = front_idx
            for y in domination_relation[x][1]:
                domination_relation[y][0] -= 1
                if domination_relation[y][0] == 0:
                    next_front.add(y)
        front_idx += 1
        curr_front = next_front
    return fronts, ranks

def crowding_distance_assignment(nondominated_set, x_obj, n_obj, norm):
    set_size = len(nondominated_set)
    crowd = [(x, x_obj[x]) for x in nondominated_set]
    crowd_dist = {x: 0 for x in nondominated_set}

    # iterate through the objective functions
    for o in range(n_obj):
        crowd = sorted(crowd, key=lambda x: x[1][o])
        crowd_dist[crowd[0][0]] = crowd_dist[crowd[-1][0]] = np.inf
        # compute crowd_distance
        for i in range(1, set_size-1):
            crowd_dist[crowd[i][0]] += (crowd[i+1][1][o] - crowd[i-1][1][o])/norm[o]
    return crowd_dist

def x_dominates_y(obj_x, obj_y):
    return all(x <= y for x, y in zip(obj_x, obj_y)) and any(x < y for x, y in zip(obj_x, obj_y))

def combine_dict(d1, d2):
    return {k: tuple(d[k] for d in (d1, d2) if k in d) for k in set(d1.keys()) | set(d2.keys())}

def nsga_ii_sort(crowd):
    xs = list(crowd.items())
    xs = sorted(xs, key=lambda x: (x[1][0], -x[1][1]))
    return [x[0] for x in xs]

def min_max(xs_obj, n_obj):
    f_obj = list(xs_obj.values())
    fmin = [min(f_obj, key=lambda x: x[o])[o] for o in range(n_obj)]
    fmax = [max(f_obj, key=lambda x: x[o])[o] for o in range(n_obj)]
    return [x - n for x, n in zip(fmax, fmin)]

# ================================================================================= #
# GA operators
# ================================================================================= #
def make_population(xs, select, crossover, mutate, sargs=None, cargs=None, margs=None):
    sargs = sargs or []
    cargs = cargs or []
    margs = margs or []

    xs_par = select(xs, *sargs)
    xs_off = crossover(xs_par, *cargs)
    xs_off = mutate(xs_off, *margs)
    return [tuple(x) for x in xs_off]

def truncate_selection(xs, n_pars=2):
    return np.array(xs[0:n_pars])

def tournament_selection(xs, n_selected=2, n_in_one_tournament=2) -> np.ndarray:
    xs = xs.copy()
    xs_rank = [(x, i) for i, x in enumerate(xs)]
    x_selected = []
    while len(x_selected) < n_selected:
        x_pool = random.choices(xs_rank, k=n_in_one_tournament)
        x_best = min(x_pool, key=lambda x: x[1])
        xs_rank.remove(x_best)
        x_selected.append(x_best[0])
    return x_selected

def uniform_crossover(xs_par, n_offspring=1, diff_parents=True):
    xs_off = []
    for _ in range(n_offspring):
        x_p1 = random.choice(xs_par)
        x_p2 = random.choice(xs_par)
        while diff_parents and len(xs_par) > 1 and np.array_equal(x_p2, x_p1):
            x_p2 = random.choice(xs_par)
        xs_off.append([random.choice(pair) for pair in zip(x_p1, x_p2)])
    return np.array(xs_off)

def single_point_crossover(xs_par, n_offspring=1, cross_pt=None, diff_parents=True):
    xs_par = np.array([x[0] for x in xs_par])
    xs_off = []
    cross_pt = cross_pt or xs_par[0].shape[0] // 2
    for _ in range(n_offspring):
        x_p1 = random.choice(xs_par)
        x_p2 = random.choice(xs_par)
        while diff_parents and len(xs_par) > 1 and np.array_equal(x_p2, x_p1):
            x_p2 = random.choice(xs_par)
        xs_off.append(np.concatenate((x_p1[:cross_pt], x_p2[cross_pt:])))
        xs_off.append(np.concatenate((x_p2[:cross_pt], x_p1[cross_pt:])))
    return np.array(xs_off)

def two_point_crossover(xs_par, n_offspring=1, cross_pts=None, diff_parents=True):
    xs_par = np.array([x[0] for x in xs_par])
    xs_off = []
    cross_pts = cross_pts if cross_pts is not None else (xs_par[0].shape[0] // 3, 2 * xs_par[0].shape[0] // 3)
    for _ in range(n_offspring):
        x_p1 = random.choice(xs_par)
        x_p2 = random.choice(xs_par)
        while diff_parents and len(xs_par) > 1 and np.array_equal(x_p2, x_p1):
            x_p2 = random.choice(xs_par)
        xs_off.append(np.concatenate((x_p1[:cross_pts[0]], x_p2[cross_pts[0]:cross_pts[1]], x_p1[cross_pts[1]:])))
        xs_off.append(np.concatenate((x_p2[:cross_pts[0]], x_p1[cross_pts[0]:cross_pts[1]], x_p2[cross_pts[1]:])))
    return np.array(xs_off)

@chromosomes_decorator
def per_gauss(x, bounds, sigma=1, mean=0, std=1):
    x += sigma * np.array(np.random.normal(loc=mean, scale=std, size=x.shape[0]))
    return check_decision_space(x, bounds)

def check_decision_space(sol, bounds):
    if len(sol) != len(bounds):
        raise ValueError("solution out of dimension")
    return np.array([max(x, b[0]) if x < b[0] else min(x, b[1]) if x > b[1] else x for x, b in zip(sol, bounds)])

# ================================================================================= #
# Multi-objective evolutionary algorithm - MOEA
# ================================================================================= #
def moea(xs, n_gen, obj_f, mo_method, breed, moargs=None, bargs=None):
    bargs = bargs or []
    moargs = moargs or []

    pop_size = len(xs)
    xs, perf = mo_method(xs, obj_f, *moargs)
    best_sol = [(xs[0], perf)]

    for i in range(n_gen):
        xs_off = breed(xs, *bargs)
        xs.extend(xs_off)
        xs, perf = mo_method(xs, obj_f, *moargs)
        # we will be using truncation replacement
        xs = xs[0:pop_size]
        # we shall prefer feasible solution as the result
        if perf[1] < best_sol[-1][1][1] or (perf[1] == best_sol[-1][1][1] and perf[0] < best_sol[-1][1][0]):
            best_sol.append((xs[0], perf))
        else:
            best_sol.append((best_sol[-1][0], best_sol[-1][1]))
    return best_sol

# ================================================================================= #
# Visualization - with a great help from chat-gpt
# ================================================================================= #
def plot_function2(obj_f, g1, g2, sols, opt, bounds, suptitle="", inftitle=["nsga-ii", "stochastic ranking"]):
    # Creating a meshgrid for x1 and x2 values
    x1 = np.linspace(bounds[0][0], bounds[0][1])
    x2 = np.linspace(bounds[1][0], bounds[1][1])
    x1, x2 = np.meshgrid(x1, x2)

    # Calculating objective function values
    Z_obj = obj_f(x1, x2)

    # Calculating constraint function values
    Z_g1 = g1(x1, x2)
    Z_g2 = g2(x1, x2)

    # Create a figure with two subplots (1 row, 2 columns)
    _, axs = plt.subplots(1, 2, figsize=(12, 5))

    # Plotting contour of the objective function for Plot
    for i in range(len(sols)):
        # objective function
        axs[i].contour(x1, x2, Z_obj, levels=20, cmap='viridis')
        # first constraint
        # used for plot legend only
        constr1 = axs[i].scatter(opt[0],opt[1],c='blue', alpha=0.3)
        axs[i].contourf(x1, x2, Z_g1, levels=[-np.inf, 0], alpha=0.3, colors='blue')
        # second constraint
        constr2 = axs[i].scatter(opt[0],opt[1],c='red', alpha=0.3)
        axs[i].contourf(x1, x2, Z_g2, levels=[-np.inf, 0], alpha=0.3, colors='red')
        # intersection
        inter = axs[i].scatter(opt[0],opt[1],c='darkviolet', alpha=0.3)
        # solution path
        sol_path = axs[i].scatter([x for x, y in sols[i]], [y for x, y in sols[i]], c='green')
        # optimal solution
        opt_pt = axs[i].scatter(opt[0], opt[1], c='lime', label='Optimal Solution')
    
        # ax params
        axs[i].legend(
            [constr1, constr2, inter, sol_path, opt_pt],
            ["g1", "g2", "g1 and g2 intersection", "best model solution path", "optimal solution"]
        )

        if inftitle:
            axs[i].set_title(inftitle[i])

    # Show the plot
    plt.xlabel('x1')
    plt.ylabel('x2')
    plt.suptitle(suptitle)
    plt.tight_layout()
    plt.show()

def plot_function1(obj_f, g1, sols, opt, bounds, suptitle="", inftitle=["nsga-ii", "stochastic ranking"]):
    # Creating a meshgrid for x1 and x2 values
    x1 = np.linspace(bounds[0][0], bounds[0][1])
    x2 = np.linspace(bounds[1][0], bounds[1][1])
    x1, x2 = np.meshgrid(x1, x2)

    # Calculating objective function values
    Z_obj = obj_f(x1, x2)

    # Calculating constraint function values
    Z_g1 = g1(x1, x2)

    # Create a figure with two subplots (1 row, 2 columns)
    _, axs = plt.subplots(1, 2, figsize=(12, 5))

    # Plotting contour of the objective function for Plot
    for i in range(len(sols)):
        # objective function
        axs[i].contour(x1, x2, Z_obj, levels=20, cmap='viridis')
        # first constraint
        # used for plot legend only
        constr1 = axs[i].scatter(opt[0],opt[1],c='red', alpha=1)
        axs[i].contour(x1, x2, Z_g1, levels=[0], alpha=1, colors='red')
        # solution path
        sol_path = axs[i].scatter([x for x, y in sols[i]], [y for x, y in sols[i]], c='green')
        # optimal solution
        opt_pt = axs[i].scatter(opt[0], opt[1], c='lime', label='Optimal Solution')
    
        # ax params
        axs[i].legend(
            [constr1, sol_path, opt_pt],
            ["g1", "best model solution path", "optimal solution"]
        )

        if inftitle:
            axs[i].set_title(inftitle[i])

    # Show the plot
    plt.xlabel('x1')
    plt.ylabel('x2')
    plt.suptitle(suptitle)
    plt.tight_layout()
    plt.show()

def show_models(models, opt_score=None, yscale="linear", plot_shape=(1, 2), suptitle="", inftitle=["nsga-ii", "stochastic ranking"]):
    # Create a figure with two subplots (1 row, 2 columns)
    _, ax = plt.subplots(plot_shape[0], plot_shape[1], figsize=(12, 5))

    for i, model in enumerate(models.keys()):
        # Plot objective function score
        ax[i].plot(models[model])

        # Ax params
        ax[i].set_yscale(yscale)
        ax[i].set_xlabel("Number of generation")
        ax[i].set_ylabel("Avg fitness score")
        if inftitle:
            ax[i].set_title(f"{inftitle[i]}")

        # Show optimal score
        if opt_score:
            o = ax[i].axhline(y=opt_score, color='r', linestyle='-', label="optimal score")
            ax[i].legend([o], ["optimal score"])

    # Show the plot
    plt.suptitle(suptitle)
    plt.show()
