"""Solve Hanoi Tower Problem
   I wanted to implement better visualisation, 
   but I did not manage to do it in time so I used this idea:
   https://www.geeksforgeeks.org/python-program-for-tower-of-hanoi/"""

def get_input():
    """get the tower height"""
    num = int(input("Enter the number of towers (integer): "))
    return num

def solve(num, src, des, aux):
    """recursive solving"""
    if num == 1:
        print ("Move disk 1 from source",src,"to destination",des)
        return

    solve(num-1, src, aux, des)
    print ("Move disk",num,"from source",src,"to destination",des)
    solve(num-1, aux, des, src)


number = get_input()
print("Let us move all disks from A to B")
solve(number, "A", "B", "C")
