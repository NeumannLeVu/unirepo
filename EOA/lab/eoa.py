"""
@author: neumalev
My implementation of evolutionary algorithms from the program EOA on CTU.
link: https://cw.fel.cvut.cz/wiki/courses/a0m33eoa/start 
"""

import random
import numpy as np

# fitness function for binary chromosome
def one_max(bits: np.ndarray) -> np.float64:
    """
    Sum of all bits in the binary chromosome.
    """
    return np.sum(bits)

def labs(bits: np.ndarray) -> np.float64:
    """
    todo
    """
    bits = convert_0_to_negative_one(bits)
    return np.sum([np.square(autocorr(bits, k)) for k in range(1, bits.shape[0])])

# fitness function for vector of real values
def sphere(bits: np.ndarray, offset: np.ndarray) -> np.float64:
    """
    Sum of squares of chromosome and offset.
    """
    return float(np.sum([np.square(s-o) for s, o in zip(bits, offset)]))

def rosenbrock(bits: np.ndarray) -> np.float64:
    """
    Rosenbrock's function
    """
    return np.sum([100*np.square(bits[i+1] - np.square(bits[i])) + np.square(1 - bits[i]) for i in range(bits.shape[0]-1)])

# perturbation - generating random chromosomes
def perturbation_bin(bits: np.ndarray, per_prob: float) -> np.ndarray:
    """
    Flip each bit in the chromosome with a given probability.
    Inspired by https://codereview.stackexchange.com/questions/252099/random-changes-in-a-list-of-binary-numbers.
    
    @Return:
        perturbated binary chromosome (np.ndarray)
    """
    if per_prob == 0:
        return bits
    if not 0 < per_prob <= 1:
        raise ValueError("Probability not in range of [0;1]")
    return np.array([1 - i if random.random() < per_prob else i for i in bits])

# helper functions
def str_to_array(str_bit: str) -> np.ndarray:
    """
    Convert a bit string or a string of real numbers to np.ndarray
    """
    arr = [float(i) for i in str_bit.split(" ")]
    return np.array(arr)

def array_to_str(arr: np.ndarray) -> str:
    """
    Convert an array of bits or real numbers to a string
    """
    string = ""
    for i in arr:
        string += str(i) + " "
    return string[:-1]

def convert_0_to_negative_one(bits: np.ndarray) -> np.ndarray:
    """
    Convert 0 to -1 in array
    """
    return np.array([-1 if i == 0 else 1 for i in bits])

def autocorr(bits: np.ndarray, k: int) -> np.float64:
    """
    Autocorrelations of bit sequence
    """
    return np.sum([bits[i]*bits[i+k] for i in range(bits.shape[0]-k)])

def bin_to_dec(bits: np.ndarray) -> int:
    """
    Convert a binary to a decimal number
    """
    power = len(bits) - 1
    dec = 0
    for i in bits:
        dec += int(i) * 2**power
        power -= 1
    return dec

def bin_to_real_mapping(bits: np.ndarray, intervals: list) -> list:
    """
    Map a binary number to a real vector space bounded by given intervals

    @Params:
        bits (str): binary chromosome
        intervals (list): list of axes ranges (tuple)

    @Return:
        list of mapping
    """
    axes = len(intervals)
    ax_from = 0
    ax_interval = len(bits)/axes
    out = []
    
    if not ax_interval.is_integer():
        raise ValueError("The binary vector length is not divisible by the dimensionality of the target vector space.")
    ax_interval = int(ax_interval)

    for i in range(axes):
        axis = intervals[i]
        ax_to = ax_from + ax_interval
        out.append(axis[0] + (axis[1]-axis[0]) * (bin_to_dec(bits[ax_from:ax_to])/(2**ax_interval-1)))
        ax_from = ax_to
    return np.array(out)

# evolutional algorithms
def local_search(bits, fit):
    """
    Implement local search algorithm.
    
    @Params:
        bits (str): binary chromosome
        fit (func): fitness function

    @Return:
        solution given by the terminating condition.
    """
    it = 0
    while not (it < 1000000 and fit(bits) > 0.5):
        bits_per = perturbation_bin(bits, 0.1)
        if fit(bits) > fit(bits_per):
            bits = bits_per
        it += 1
    return bits

print(rosenbrock(np.array([-.1, -.2])))
