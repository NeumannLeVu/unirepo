"""
@author: neumalev
My implementation of evolutionary algorithms from the program EOA on CTU.
I did use ChatGPT in some part of the code for vectorization to speed up.
link: https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/start 
"""

import numpy as np
import matplotlib.pyplot as plt
# from lab.py import * # todo import from other python files


# test function for a binary chromosome
# ====================================================================
def one_max(chromosome: np.ndarray) -> np.float64:
    """
    One Max function: sum of all gens in a chromosome.
    Basic function, easy to optimize. 
    It serves as a sanity check of your algorithm.
    """
    return np.sum(chromosome)

def labs(chromosome: np.ndarray) -> np.float64:
    """
    Low-Autocorrelation Binary Sequence function: 
    Sum of squares of autocorrelations of sequence, 
    where 1 => 1 and 0 => -1. A hard binary problem.
    """
    seq = chromosome_to_sequence(chromosome)
    return np.sum([np.square(autocorrelation(seq, k)) for k in range(1, seq.shape[0])])


# test function for a real value chromosome
# ====================================================================
def sphere(chromosome: np.ndarray, offset: np.ndarray) -> np.float64:
    """
    Sphere function: f(x,y)=x-y, where x = chromosome, y = offset.
    Basic, easy to optimize function of real arguments. 
    It serves as a sanity check of your algorithm.
    """
    return np.sum(np.square(chromosome - offset))

def rosenbrock(chromosome: np.ndarray, a=1, b=100) -> np.float64:
    """
    Rosenbrock's function: f(x,y)=(a-x)^2+b(y-x^2)^2, 
    where x chromosome[:-1], y = chromosome[1:], a and b are some coefs.
    Used as a performance test problem for optimization algorithms. 
    It helps assess the optimization capabilities of algorithms by 
    presenting a challenging, non-convex, and multimodal landscape.
    """
    # return np.sum([b*np.square(chromosome[i+1] - np.square(chromosome[i])) + np.square(a - chromosome[i]) for i in range(chromosome.shape[0]-1)]) # original
    return np.sum(b * (chromosome[1:] - chromosome[:-1] ** 2) ** 2 + (a - chromosome[:-1]) ** 2)

def linear(chromosome: np.ndarray, coefs: np.ndarray, bias=0.0) -> np.float64:
    """
    Linear function: f(x) = c0 + c1*x1 + ..., where c are coefs.
    The results on linear function shows how your algorithm behaves 
    if you initialize it in a wrong way, i.e., when the population 
    does not surround the optimum. 
    """
    return bias + coefs @ chromosome.T

def step(chromosome: np.ndarray, coefs: np.ndarray, bias=0) -> np.float64:
    """
    Linear function: f(x) = c0 + lower_bound(c1*x1) + ..., where c are coefs.
    Step function is similar to linear function, but it has a step-wise character.
    """
    return bias + np.sum(np.array(np.floor(chromosome * coefs)))

# slightly different result from tests for float values
def rastrigin(chromosome: np.ndarray, coef=10) -> np.float64:
    """
    Rastrigin function: f(x) = A*n + suma(1->n)[x_i^2 - A*cos(2*pi*x_i)], 
    where A is coef, x is chromosome, n is chromosome length.
    Rastrigin's function is separable and multimodal (has many local optima). 
    It looks like a bended eggholder. While the function has many local minima, 
    the global minimum is unique, with all components of the input vector being zero.
    """
    return coef * chromosome.shape[0] + np.sum(np.square(chromosome) - coef * np.cos(2*np.pi*chromosome))

# slightly different result from tests for float values
def griewank(chromosome: np.ndarray, bias=1, coef=1/4000) -> np.float64:
    """
    Grienwank function: A + B*suma(1->n)[x_i^2] + product(1->n)[cos(x_i/sqrt(i))],
    where A is bias (usually 1), B is coef (usually 1/4000), x is a chromosome, 
    n is chromosome length.
    Griewank's function is multimodal too (similar to Rastrigin),but 
    it has more local optima and is not separable. The function is known 
    for having multiple global minima. The global minimum is defined at 
    f(x)=0 when x_i=0 for all i.
    """
    # return bias + coef * np.sum(np.array([np.square(x) for x in chromosome])) - np.prod(np.array([np.cos(y/np.sqrt(j+1)) for j, y in enumerate(chromosome)]))
    return bias + coef * np.sum(np.square(chromosome)) - np.prod(np.cos(chromosome / np.sqrt(np.arange(1, chromosome.shape[0] + 1))))
    
def schwefel(chromosome: np.ndarray) -> np.float64:
    """
    - suma(1->n)[x_i * sin(sqrt(abs(x_i)))], 
    where x is a chromosome, n is chromosome length.
    Schwefel's is multimodal too, but its 
    local optima are the closer to each other, 
    the further you are from global optimum.
    Its minimal value is -418.9829*D
    Thus, it has some deceptive features. 
    """
    return 418.9829*chromosome.shape[0] - np.sum(chromosome * np.sin(np.sqrt(np.abs(chromosome))))


# perturbation - generate random chromosome
# ====================================================================
def per_bin(chromosome: np.ndarray, per_prob: float) -> np.ndarray:
    """
    The operator should flip each bit in the chromosome with a given probability.
    Inspired by https://codereview.stackexchange.com/questions/252099/random-changes-in-a-list-of-binary-numbers..
    """
    if not (0 <= per_prob <= 1):
        raise ValueError("Probability not in range of [0;1]")
    random_array = np.random.random(chromosome.shape[0])
    return np.where(random_array < per_prob, 1 - chromosome, chromosome)

def per_gauss(chromosome: np.ndarray, sigma=1, mean=0, std=1) -> np.ndarray:
    """
    The operator should create the perturbed vector by adding a vector of real numbers, 
    each sampled from a normal distribution N(0,sigma^2).
    """
    return chromosome + sigma * np.array(np.random.normal(loc=mean, scale=std, size=chromosome.shape[0]))

# todo
def perturbation_cauchy():
    pass

def point_neighbourhood():
    pass


# helper functions
# ====================================================================
def chromosome_to_sequence(chromosome: np.ndarray) -> np.ndarray:
    """
    Create a sequence from a binary chromosome, where 0 is converted to -1.
    """
    return np.array([-1 if i == 0 else 1 for i in chromosome])

def autocorrelation(chromosome: np.ndarray, k: int) -> np.float64:
    """
    Suma(1->n-k)[x_i * x_i+k].
    """
    # return np.sum([chromosome[i] * chromosome[i+k] for i in range(chromosome.shape[0]-k)])
    return np.sum(chromosome[:chromosome.shape[0]-k] * chromosome[k:])

def bin_chromosome_to_dec(chromosome: np.ndarray) -> int:
    """
    Convert a binary chromosome (np.ndarray) to a decimal number.
    """
    power = len(chromosome) - 1
    dec = 0
    for i in chromosome:
        dec += int(i) * 2**power
        power -= 1
    return dec

def bin_to_real_mapping(chromosome: np.ndarray, ranges_for_axes: list) -> np.ndarray:
    """
    Map a binary chromosome to a real vector space bounded by given ranges.
    """
    number_of_axes = len(ranges_for_axes)
    ax_range = len(chromosome)/number_of_axes
    if not ax_range.is_integer():
        raise ValueError("The binary vector length is not divisible by the dimensionality of the target vector space.")
    ax_range = int(ax_range)
    ax_from = 0
    out = []

    for i in range(number_of_axes):
        ax = ranges_for_axes[i]
        ax_to = ax_from + ax_range
        out.append(ax[0] + (ax[1]-ax[0]) * (bin_chromosome_to_dec(chromosome[ax_from:ax_to])/(2**ax_range-1)))
        ax_from = ax_to
    return np.array(out)


# tester
# ====================================================================
# todo
def tester():
    pass

def str_to_arr(str_bit: str) -> np.ndarray:
    """
    Convert a string of bits or real numbers to a chromosome.
    """
    arr = [float(i) for i in str_bit.split(" ")]
    return np.array(arr)

def arr_to_str(arr: np.ndarray) -> str:
    """
    Convert a chromosome to a string of bits or real numbers.
    """
    string = ""
    for i in arr:
        string += str(i) + " "
    return string[:-1]


# visualization
# ====================================================================
def visualization(fit_scores: list, yscale='linear'):
    """
    Visualize fitness function scores.
    """
    plt.plot(fit_scores)
    plt.yscale(yscale)
    plt.xlabel("Number of iteration")
    plt.ylabel("Score")
    plt.title(f"Fitness function score on {yscale} scale")


# algorithms
# ====================================================================
def local_search(fit, fit_args: list, per, per_args: list, term, one_fifth=False, max_it=1000000) -> np.ndarray:
    """
    Implement the local search algorithm.
    
    @Params:
        fit (func): fitness function
        fit_args (list): list of fitness function arguments
        per (func): perturbation function
        per_args (list): list of perturbation arguments
        term (func): terminational condition, 
                     requires fit and fit_args as args
        one_fifth (bool): apply one fifth rule
        max_it (int): iteration limit 

    @Return:
        Solution of the local minimum or its close proximity.
    """
    it = 0
    fit_scores = []
    fit_perturbated_args = fit_args.copy()
    fit_score = fit(*fit_args)
    if one_fifth:
        per_args.append(1)

    while it < max_it and not term(fit, fit_args):
        per_args[0] = fit_args[0]
        fit_perturbated_args[0] = per(*per_args)
        is_better = fit(*fit_args) > fit(*fit_perturbated_args)
        if one_fifth:
            per_args[-1] = per_args[-1] * np.exp(int(is_better)-1/5)**(1/np.sqrt(fit_args[0].shape[0]+1))
        if is_better:
            fit_args[0] = fit_perturbated_args[0]
            fit_score = fit(*fit_args)
        fit_scores.append(fit_score)
        it += 1
    return fit_args[0], fit_scores

def term_cond(fit, fit_args: list) -> bool:
    """
    Terminal condition for the fitness function if known.
    """
    return fit(*fit_args) == 0


# playground
# ====================================================================
init_chromosome = np.array([-1,-5])
init_offset = np.array([1,1])

solution, history = local_search(sphere, [init_chromosome, init_offset],per=per_gauss, per_args=[init_chromosome], one_fifth=True, term=term_cond, max_it=1000)
print(f"Init chromosome: {init_chromosome}")
print(f"Solution: {solution}")
visualization(history, 'log')
