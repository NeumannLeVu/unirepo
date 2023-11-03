"""
@author: Le Vu Nemann
@project: source code for LS and EA
@description: implement functions for LS and EA from the course
https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/hw/hw1 on CTU FEE.
@last_update: 30.10.2023
"""
import heapq
import math
import numpy as np
import matplotlib.pyplot as plt
from matplotlib import gridspec
from matplotlib.animation import FuncAnimation
from IPython.display import HTML


# ================================================================================= #
# decorator #
# ================================================================================= #
def solutions_decorator(func):
    def wrapper(*args):
        if all(isinstance(item, np.ndarray) for item in args[0]):
            return np.array([func(chromosome, *args[1:]) for chromosome in args[0]])
        else:
            return func(*args)
    return wrapper

def for_loop_decorator(range_arg=10):
    def decorator(func):
        def wrapper(*args, **kwargs):
            results = []
            for _ in range(range_arg):
                x, result = func(*args, **kwargs)
                results.append(result)
            return x, np.sum(np.array(results), axis=0) / range_arg
        return wrapper
    return decorator

def paths_decorator(func):
    def wrapper(*args, **kwargs):
        if args[0].ndim > 1:
            return [func(path, *args[1:]) for path in args[0]]
        else:
            return [func(*args)]
    return wrapper

# ================================================================================= #
# parser #
# ================================================================================= #
def get_euc2d_cities(file):
    cities = {}
    while 1:
        city = file.readline()[:-1].split(" ")
        if "EOF" in city:
            break
        # rm "" from parser ... why python? Just why?
        city = [c for c in city if c]
        cities[int(city[0])-1] = np.array([np.float64(city[1]), np.float64(city[2])])
    return cities

def open_tsp(file_path):
    cities = {}
    with open(file_path, 'r') as file:
        line = ""
        while "EDGE_WEIGHT_TYPE" not in line:
            line = file.readline()

        distance_metric = line.split(" ")[-1]
        if "EUC_2D" not in distance_metric:
            raise NotImplementedError

        while "NODE_COORD_SECTION" not in line:
            line = file.readline()
        if "EUC_2D" in distance_metric:
            cities = get_euc2d_cities(file)
    return cities, distance_metric

def open_opt(file_path):
    opt_x = []
    with open(file_path, 'r') as file:
        line = ""
        while "TOUR_SECTION" not in line:
            line = file.readline()

        while 1:
            line = file.readline()[:-1]
            if "-1" in line:
                break
            opt_x.append(int(line)-1)
    return np.array(opt_x)

# ================================================================================= #
# fitness functions #
# ================================================================================= #
@solutions_decorator
def fit_euc2d(x, coord):
    score = 0
    for i in range(1, x.shape[0]):
        score += euc2d(coord[x[i-1]], coord[x[i]])
    score += euc2d(coord[x[-1]], coord[x[0]])
    return score

# ================================================================================= #
# local search
# ================================================================================= #
def local_search(init_x, fit, per, fargs=None, pargs=None, term=None, targs=None, max_it=10000) -> tuple:
    fargs = fargs or []
    pargs = pargs or []
    targs = targs or []
    it = 0
    terminate = False
    bsf_x = init_x
    bsf_score = fit(bsf_x, *fargs)
    fit_scores = [bsf_score]
    fit_x = [bsf_x]

    while it < max_it and not terminate:
        if term is not None:
            terminate = term(bsf_score, *targs)
        y = per(bsf_x, *pargs)
        score_y = fit(y, *fargs)
        if score_y < bsf_score:
            bsf_x, bsf_score = y, score_y
        fit_scores.append(bsf_score)
        fit_x.append(bsf_x)
        it += 1
    return np.array(fit_x), fit_scores

# ================================================================================= #
# evolutionary algorithm
# ================================================================================= #
def evolutinary_algorithm(init_xs, fit, breed, replace, fargs=None, bargs=None, rargs=None, term=None, targs=None, max_it=1000) -> tuple:
    fargs = fargs or []
    bargs = bargs or []
    rargs = rargs or []
    targs = targs or []
    it = 0 
    terminate = False
    xs = {k: v for v, k in zip(init_xs, fit(init_xs, *fargs))}
    bsf_score = min(xs)
    bsf_x = xs[bsf_score]
    fit_scores = [bsf_score]
    fit_x = [bsf_x]

    while it < max_it and not terminate:
        if term is not None:
            terminate = term(bsf_score, *targs)
        xs_n = breed(xs, *bargs)
        xs_n = {k: v for v, k in zip(xs_n, fit(xs_n, *fargs))}
        xs_n_score = min(xs_n)
        if xs_n_score < bsf_score:
            bsf_x, bsf_score = xs_n[xs_n_score], xs_n_score
        replace(xs, xs_n, *rargs)
        fit_scores.append(bsf_score)
        fit_x.append(bsf_x)
        it += 1
    return np.array(fit_x), fit_scores


# ================================================================================= #
# memetic algorithm (EA + LS)
# ================================================================================= #
def memetic(init_xs, fit, breed, replace, fargs=None, bargs=None, rargs=None, term=None, targs=None, max_it=1000, ls_turns=1, ls_it=100) -> tuple:
    fargs = fargs or []
    bargs = bargs or []
    rargs = rargs or []
    targs = targs or []
    it = 0 
    terminate = False
    pargs = bargs[5] if len(bargs) == 6 else None
    xs = {k: v for v, k in zip(init_xs, fit(init_xs, *fargs))}
    bsf_score = min(xs)
    bsf_x = xs[bsf_score]
    fit_scores = []
    fit_x = [bsf_x]
    on_turn = 0
    max_it_ = max_it - ls_it*ls_turns
    turn_it = max_it_//ls_turns

    if ls_turns*ls_it + max_it_ != max_it or max_it_ <= 0:
        raise ValueError("the number of LS iteration would result to have zero or negative EA iteration")
    
    while it < max_it_ and not terminate:
        if term is not None:
            terminate = term(bsf_score, *targs)
        xs_n = breed(xs, *bargs)
        xs_n = {k: v for v, k in zip(xs_n, fit(xs_n, *fargs))}
        xs_n_score = min(xs_n)
        if xs_n_score < bsf_score:
            bsf_x, bsf_score = xs_n[xs_n_score], xs_n_score
        replace(xs, xs_n, *rargs)
        if (on_turn < ls_turns) and (it % turn_it == 0):
            on_turn += 1
            xs_ls = np.array([x for x in xs.values()])
            xs = {}
            ls_bsf_score = [bsf_score]
            for i in range(xs_ls.shape[0]):
                sol, results = local_search(xs_ls[i], fit, bargs[2], fargs, pargs, term, targs, ls_it)
                xs_ls[i] = sol[-1]
                if results[-1] < ls_bsf_score[-1]:
                    ls_bsf_score = results[1:]
                while results[-1] in xs.keys():
                    results[-1] += 1
                xs[results[-1]] = sol[-1]
            if ls_bsf_score[-1] >= bsf_score: # no improvement from LS, keep the same score
                fit_scores.extend([bsf_score for _ in range(ls_it)])
            else:
                fit_scores.extend(ls_bsf_score)
            if ls_bsf_score[-1] < bsf_score:
                bsf_x, bsf_score = xs[ls_bsf_score[-1]], ls_bsf_score[-1]
        fit_scores.append(bsf_score)
        fit_x.append(bsf_x)
        it += 1
    return np.array(fit_x), fit_scores


# ================================================================================= #
# perturbator operators
# ================================================================================= #
@solutions_decorator
def per_move(x, size=1):
    x = x.copy()
    for _ in range(size):
        i = np.random.randint(x.shape[0]-2)
        j = np.random.randint(i+1, x.shape[0])
        b = x[i]
        c = x[i+1:j+1]
        x[i:j] = c
        x[j] = b
    return x

@solutions_decorator
def per_swap(x, size=2):
    x = x.copy()
    indices = np.random.choice(x.shape[0], size=size, replace=False)
    temp = [x[i] for i in indices]
    for i in range(len(indices) - 1):
        x[indices[i + 1]] = temp[i]
    x[indices[0]] = temp[-1]
    return x

@solutions_decorator
def per_rev(x, i=None, size=None):
    x = x.copy()
    if i is None:
        i = np.random.randint(0, x.shape[0], size=1)[0]
    if size is None:
        size = np.random.randint(2, x.shape[0], size=1)[0]
    size = size = min(size, x.shape[0] - i)
    j = i+size
    subx = x[i:j]
    x[i:j] = subx[::-1]
    return x

# ================================================================================= #
# selection strategies
# ================================================================================= #
def rank_selection(xs: list, n_fit=2):
    min_keys = heapq.nsmallest(n_fit, xs.keys())
    return np.array([xs[i] for i in min_keys])

# ================================================================================= #
# crossover strategies
# ================================================================================= #
def cycle_crossover(xps, n_offs=0):
    n_offs = xps.shape[0] if n_offs <= 0 else n_offs
    xoffs = []
    for _ in range(n_offs):
        idx = np.random.choice(xps.shape[0], size=2, replace=False)
        xp1, xp2 = xps[idx[0]], xps[idx[1]]
        init_i = np.random.randint(xp1.shape[0])
        xoff = np.ones(xp1.shape[0]) * -1
        i = init_i
        while 1:
            xoff[i] = xp1[i]
            i = np.where(xp1 == xp2[i])[0][0]
            if i == init_i:
                break
        for i in range(xp1.shape[0]):
            if xoff[i] == -1:
                xoff[i] = xp2[i]
        xoffs.append(xoff)
    return np.array(xoffs)

def order_crossover(xps, n_offs=2, i=None, j=None):
    xoffs = []
    for _ in range(n_offs):
        idx = np.random.choice(xps.shape[0], size=2, replace=False)
        xp1, xp2 = xps[idx[0]], xps[idx[1]]
        i = i or np.random.randint(xp1.shape[0])
        j = j or (i + np.random.randint(xp1.shape[0])) % xp1.shape[0]
        if i > j:
            j, i = i, j
        xoff = np.ones(xp1.shape[0]) * -1
        xoff[i:j] = xp1[i:j]
        indices = []
        for x in xp1[i:j]:
            indices.append(np.where(xp2 == x)[0][0])
        xp2_ = np.delete(xp2.copy(), indices)
        for i in range(xp2_.shape[0]):
            xoff[(j+i) % xp1.shape[0]] = xp2_[i]
        xoffs.append(xoff)
    return np.array(xoffs)

# ================================================================================= #
# replacement strategies
# ================================================================================= #
def rank_replacement(xs, xs_n, n_drop=np.inf):
    n_drop = min(len(xs_n), n_drop)
    xs_size = len(xs)
    xs.update(xs_n)
    for _ in range(n_drop):
        if len(xs) <= xs_size:
            break
        x_worst = max(xs)
        del xs[x_worst]

# ================================================================================= #
# visualization
# ================================================================================= #
def show_scores(alg_score, alg_title, pltsize=(10, 10),  alg_legend=None, opt_score=None, yscale="log"):
    plt.figure(figsize=pltsize)
    plt.plot(alg_score, label=alg_legend)

    if opt_score is not None:
        plt.axhline(y = opt_score, color = 'r', linestyle = '-', label="optimal score")
    if alg_legend is not None:
        plt.legend()

    plt.xlabel("Number of iteration")
    plt.ylabel("Avg fitness score")
    plt.yscale(yscale)
    plt.title(alg_title)
    plt.show()

def show_sub_models(alg_dict, alg_title, pltsize=(10, 10),  alg_legend=None, opt_score=None, yscale="log"):
    plt.figure(figsize=pltsize)

    for alg in alg_dict.keys():
        plt.plot(alg_dict[alg], label=alg)

    if opt_score is not None:
        plt.axhline(y = opt_score, color = 'r', linestyle = '-', label="optimal score")
    if alg_legend is not None:
        plt.legend()

    plt.xlabel("Number of iteration")
    plt.ylabel("Avg fitness score")
    plt.yscale(yscale)
    plt.title(alg_title)
    plt.show()

def show_models(alg_dict, pltsize=(10, 10), opt_scores=None, yscale="log"):
    fig = plt.figure(figsize=pltsize, constrained_layout=True)
    spec = gridspec.GridSpec(ncols=2, nrows=math.ceil(len(alg_dict)/2), figure=fig)

    for i, prob in enumerate(zip(alg_dict.keys(), opt_scores)):
        prob, opt = prob
        ax = fig.add_subplot(spec[i // 2, i % 2])
        ax.set_title(prob)
        ax.set_yscale(yscale)
        ax.set_xlabel("Number of iteration")
        ax.set_ylabel("Avg fitness score")
        if opt_scores:
            ax.set_ylim(ymin=opt*0.9, ymax=max(alg_dict[prob].values(), key=(lambda key: key[0]))[0] * 1.1)
        
        for alg in alg_dict[prob].keys():
            ax.plot(alg_dict[prob][alg], label=alg)
        
        if opt_scores:
            ax.axhline(y=opt, color='r', linestyle='-', label="optimal score")
        ax.legend()

@paths_decorator
def create_map(paths, coord):
    cities = []
    for city in paths:
        x, y = coord[city]
        cities.append((x, y))
    cities.append(coord[paths[0]])
    return cities

def show_one_map(city_path, plt_title, plt_size=(6, 6), xlim=(-100, 1800), ylim=(-100, 1300)):
    plt.figure(figsize=plt_size)
    for path in city_path:
        x = [x for x, y in path]
        y = [y for x, y in path]
        plt.plot(x, y, marker='o')

    plt.xlim(xlim[0], xlim[1])
    plt.ylim(ylim[0], ylim[1])
    plt.title(plt_title)
    plt.xlabel('X-axis')
    plt.ylabel('Y-axis')
    plt.show()

def cmp_maps(city_path, opt_path, ax1_title="", ax2_title="", plt_size=(6, 6), xlim=(-100, 1800), ylim=(-100, 1300)):
    fig = plt.figure(figsize=plt_size, constrained_layout=True)
    spec = gridspec.GridSpec(ncols=2, nrows=1, figure=fig)
    
    for path in city_path:
        x = [x for x, y in path]
        y = [y for x, y in path]
        ax1 = fig.add_subplot(spec[0, 0])
        ax1.plot(x, y, marker='o')
        ax1.set_title(ax1_title)
        ax1.set_xlabel("x-axis")
        ax1.set_ylabel("y-axis")
        ax1.set_xlim(xmin=xlim[0], xmax=xlim[1])
        ax1.set_ylim(ymin=ylim[0], ymax=ylim[1])

    for path in opt_path:
        x = [x for x, y in path]
        y = [y for x, y in path]
        ax2 = fig.add_subplot(spec[0, 1])
        ax2.plot(x, y, marker='o')
        ax2.set_title(ax2_title)
        ax2.set_xlabel("x-axis")
        ax2.set_ylabel("y-axis")
        ax2.set_xlim(xmin=xlim[0], xmax=xlim[1])
        ax2.set_ylim(ymin=ylim[0], ymax=ylim[1])

    plt.show()

# credit to Chat GPT
def show_map_animated(city_paths, fig_size=(6, 6)):
    fig, ax = plt.subplots(figsize=fig_size)
    ax.set_xlim(-100, 1800)
    ax.set_ylim(-100, 1300)
    line, = ax.plot([], [], 'o-')
    def animate(i):
        line.set_data(*zip(*city_paths[i]))
        return line,
    ani = FuncAnimation(fig, animate, frames=len(city_paths), interval=1000, blit=True)
    return HTML(ani.to_jshtml())

# ================================================================================= #
# additional functions
# ================================================================================= #
def euc2d(a, b):
    return np.sqrt(np.sum(np.square(a-b)))

def init_population(init_x, pop_size):
    init_xs = []
    for _ in range(pop_size):
        x = init_x.copy()
        np.random.shuffle(x)
        init_xs.append(x)
    return np.array(init_xs)

def breed_pipe(xs, select, crossover, mutate, sargs=None, cargs=None, margs=None) -> list:
    sargs = sargs or []
    cargs = cargs or []
    margs = margs or []
    x_parents = select(xs, *sargs)
    x_offs = crossover(x_parents, *cargs)
    x_offs = mutate(x_offs, *margs)
    return x_offs
