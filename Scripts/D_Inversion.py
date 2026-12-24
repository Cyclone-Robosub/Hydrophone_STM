import numpy as np
from numpy.linalg import inv

def main():
    #Assuming H0 is origin. 
    D_H1_row = np.array([])
    D_H2_row = np.array[[]]
    D_H3_row = np.array([])
    D_Matrix = np.matrix(D_H1_row, D_H2_row, D_H3_row)
    D_Inv = inv(D_Matrix)

if __name__ == "__main__":
    main()
