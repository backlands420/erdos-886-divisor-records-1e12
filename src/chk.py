# independent brute force for small n: factor by trial over divisors, exact integer comparison of the window
import math,sys
N=2*10**7
res={}
# divisor-driven enumeration with a different loop order (d first, then multiples), pure Python
from array import array
for eps in (0.25,0.2,0.15,0.1):
    c=bytearray(N+1); e=0.5-eps
    for d in range(2,int(N**0.5+N**e)+3):
        w=d**0.8
        start=max(d, int(max(d-w,0)**2)//d*d)
        for n in range(start or d, min(N+1,d*d), d):
            if d-math.sqrt(n) < n**e: c[n]+=1
    first={}
    for n in range(1,N+1):
        k=c[n]
        if k and k not in first: first[k]=n
    for k in sorted(first): print("%.2f %d %d"%(eps,k,first[k]))
