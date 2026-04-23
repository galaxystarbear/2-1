import sympy
import numpy as np
A=sympy.Matrix([[1,3,-5,3],[-1,-5,8,4],[4,2,-5,-7],[-2,-4,7,5]])
#A=sympy.Matrix([[2,4,1],[1,-2,1],[0,5,-1]])

L,U,P=A.LUdecomposition()
print("L=", np.array(L.tolist()))
print("U=", np.array(U.tolist()))