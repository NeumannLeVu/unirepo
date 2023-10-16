"""
@author: neumalev
My implementation of evolutionary algorithms from the program EOA on CTU.
link: https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/start 
"""

import random
import numpy as np
import matplotlib as plt
#from lab1.py import *

#todo - rm decorators for vectorize operations!

# fitness function for a binary chromosome
# ====================================================================
def one_max(chromosome: np.ndarray) -> np.float64:
    """
    Sum of all gens in a binary chromosome.
    """
    return np.sum(chromosome)

def labs(chromosome: np.ndarray) -> np.float64:
    """
    Sum of squares of autocorrelations of sequence of 1 and -1.
    """
    seq = chromosome_to_sequence(chromosome)
    return np.sum([np.square(autocorrelation(seq, k)) for k in range(1, seq.shape[0])])


# fitness function for a real value chromosome
# ====================================================================
def sphere(chromosome: np.ndarray, offset: np.ndarray) -> np.float64:
    """
    Sum of squares of diffenrences between genes and offset.
    """
    return np.sum([np.square(s-o) for s, o in zip(chromosome, offset)])

def rosenbrock(chromosome: np.ndarray, a=1, b=100) -> np.float64:
    """
    Rosenbrock's function: f(x,y)=(a−x)^2+b(y−x^2)^2.
    """
    return np.sum([b*np.square(chromosome[i+1] - np.square(chromosome[i])) + np.square(a - chromosome[i]) for i in range(chromosome.shape[0]-1)])

def linear(chromosome: np.ndarray, coefs: np.ndarray, bias=0.0) -> np.float64:
    """
    Sum of product of the chromosome and coefficients.
    """
    return bias + coefs @ chromosome.T

def step(chromosome: np.ndarray, coefs: np.ndarray, bias=0) -> np.float64:
    """
    Sum of product of the lower bound of chromosome and coefficients.
    Step function is similar to linear function, but it has a step-wise character.
    """
    # return bias + np.sum(np.array([np.floor(x * a) for x, a in zip(chromosome, coefs)])) # original
    return bias + np.sum(np.array(np.floor(chromosome * coefs))) # chat gpt suggestion

# slightly different from test for:
# -0.1 -0.2 : 8.869660112501052
# -0.1 -1.2 -2.3 -3.4 -4.5 -5.6 -6.7 -7.8 -8.9 -9.1 : 439.5698300562505
def rastrigin(chromosome: np.ndarray, coef=10) -> np.float64:
    """
    Sum of coef * chromosome length gene^2 - coef * cos(2*pi*gene).
    Rastrigin's function is separable and multimodal (has many local optima). It looks like a bended eggholder.
    """
    # return coef * chromosome.shape[0] + np.sum(np.array([np.square(x) - coef * np.cos(2*np.pi*x) for x in chromosome])) # original
    return coef * chromosome.shape[0] + np.sum(np.square(chromosome) - coef * np.cos(2*np.pi*chromosome))

# slightly different from test for:
# 0.5 : 0.12247993810962732
# all other floats
def griewank(chromosome: np.ndarray, bias=1, coef=1/4000) -> np.float64:
    """
    Sum of bias and sum of squares of genes and product of cosine of genes / sqrt(i).
    Griewank's function is multimodal too (similarl to Rastrigin), but it has more local optima and is not separable. 
    """
    return bias + coef * np.sum(np.array([np.square(x) for x in chromosome])) - np.prod(np.array([np.cos(y/np.sqrt(j+1)) for j, y in enumerate(chromosome)]))

def schwefel(chromosome: np.ndarray) -> np.float64:
    """
    Sum of genes * sin(sqrt(abs(genes))).
    Schwefel's is multimodal too, but its local optima are the closer to each other, the further you are from global optimum.
    Thus, it has some deceptive features. 
    """
    return - np.sum(np.array([x * np.sin(np.sqrt(np.abs(x))) for x in chromosome]))


# perturbation - generate random chromosome
# ====================================================================
def perturbation_bin(chromosome: np.ndarray, per_prob: float) -> np.ndarray:
    """
    The operator should flip each bit in the chromosome with a given probability.
    Inspired by https://codereview.stackexchange.com/questions/252099/random-changes-in-a-list-of-binary-numbers..
    """
    if not (0 <= per_prob <= 1):
        raise ValueError("Probability not in range of [0;1]")
    return np.array([1 - i if random.random() < per_prob else i for i in chromosome])

def perturbation_gauss(chromosome: np.ndarray, mean=0, std=1) -> np.ndarray:
    """
    The operator should create the perturbed vector by adding a vector of real numbers, 
    each sampled from a normal distribution N(0,sigma^2).
    """
    return chromosome + np.array(np.random.normal(loc=mean, scale=std, size=chromosome.shape[0]))

# todo
def perturbation_cauchy():
    pass

def point_neighbourhood():
    pass


# helper functions
# ====================================================================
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

def chromosome_to_sequence(chromosome: np.ndarray) -> np.ndarray:
    """
    Create a sequence, where 0s are converted to -1s in the chromosome.
    """
    return np.array([-1 if i == 0 else 1 for i in chromosome])

def autocorrelation(chromosome: np.ndarray, k: int) -> np.float64:
    """
    Sum of products of gen[i] * gen[i+k].
    """
    return np.sum([chromosome[i] * chromosome[i+k] for i in range(chromosome.shape[0]-k)])

def bin_chromosome_to_dec(chromosome: np.ndarray) -> int:
    """
    Convert a binary chromosome to a decimal number.
    """
    power = len(chromosome) - 1
    dec = 0
    for i in chromosome:
        dec += int(i) * 2**power
        power -= 1
    return dec

def bin_to_real_mapping(chromosome: np.ndarray, intervals: list) -> np.ndarray:
    """
    Map a binary chromosome to a real vector space bounded by given intervals.

    @Params:
        chromosome (np.ndarray): binary chromosome
        intervals (list): list of ranges for axes (tuple)

    @Return:
        array of mapping
    """
    number_of_axes = len(intervals)
    ax_range = len(chromosome)/number_of_axes
    if not ax_range.is_integer():
        raise ValueError("The binary vector length is not divisible by the dimensionality of the target vector space.")
    ax_range = int(ax_range)
    ax_from = 0
    out = []

    for i in range(number_of_axes):
        ax = intervals[i]
        ax_to = ax_from + ax_range
        out.append(ax[0] + (ax[1]-ax[0]) * (bin_chromosome_to_dec(chromosome[ax_from:ax_to])/(2**ax_range-1)))
        ax_from = ax_to
    return np.array(out)


# visualization
# ====================================================================
def visualization():
    pass

# algorithms
# ====================================================================
def local_search(fit, fit_args, per, per_args, termination, max_it = 1000000):
    """
    Implement the local search algorithm.
    
    @Params:
        fit (func): fitness function
        fit_args (list): list of fitness function arguments
        per (func): perturbation function
        per_args (list): list of perturbation arguments
        termination (func): termination function
        max_it (int): iteration limit 

    @Return:
        solution given by the terminating condition.
    """
    it = 0
    chromosome_history = []
    fit_perturbated_args = fit_args.copy()
    fit_score = fit(*fit_args)
    while it < max_it and not termination(fit, fit_args): # and fit(chromosome) > termination):
        per_args[0] = fit_args[0]
        fit_perturbated_args[0] = per(*per_args)
        if fit(*fit_args) > fit(*fit_perturbated_args):
            fit_args[0] = fit_perturbated_args[0]
            fit_score = fit(*fit_args)
        chromosome_history.append(fit_score)
        it += 1
    return fit_args[0], chromosome_history

#todo
def local_search_with_one_fifths_rule():
    pass


def termination_cond(fit, fit_args):
    return fit(*fit_args) == 0


init_chromosome = np.array([-5,-5])
init_offset = np.array([1,1])

solution, history = local_search(sphere, [init_chromosome, init_offset],per=perturbation_gauss, per_args=[init_chromosome], termination=termination_cond, max_it=1000)
print(f"\nInit chromosome: {init_chromosome}")
print(f"Solution: {solution}")
# print(f"Historical solutions: {history}")
