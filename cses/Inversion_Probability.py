######################################################
######################################################
######################################################
######################################################
# We can ask simpler Q: What is the expected number of
# inversions in a permutation p of the numbers 1 ... n
# if we have sorted permutation 1 ... n the inversions
# are 0, and if its reversed n ... 3 2 1 the number of
# inversions are N := n-1 + n-2 + ... + 1 = (n-1)n/2,
# so we can use the formula E[I] = sum(i=0,N) iP(i),
# but P(i) here is a bit messy to calculate, still E
# can be calculated using its linearity. For a given
# permutation p We define a random variable
# X[ij] = 1, if i < j and p[i] > p[j], and X[ij] = 0
# otherwise. Then going through all pairs (i,j) i < j
# the sum of X[ij] will be the number of inversions,
# so E[sum(1<=i<j<=n)X[ij]] = sum(1<=i<j<=n)E[X[ij]],
# calculating E[X[ij]] is more simple:
# E[X[ij]] = 0P(p[i] < p[j]) + 1P(p[i] > p[j]) =
######################################################
# = P(p[i] > p[j]), cos the permutation is random this
# is 1/2 and the number of all sorted pairs is
# n(n-1)/2, zo E[I] = n(n-1)/4
#
# In this problem the formula is the same but X[ij]
# are different, so we have 1 <= p[i] <= R[i] for a
# given Rs, there are two scenarios for i < j:
# a) R[i] <= R[j],       Here if we pick some x for 
#                        (x,y) there will be inversion
# ********** R[i]        if y is in (1..x-1), so the 
# ***************** R[j] total number of inversions is:
#                        sum(x=1..Ri)(x-1)=Ri(Ri-1)/2
# all pairs are RiRj, so
# E[X[ij]] = (R[i]-1)/2R[j]
######################################################
# b) R[i] > R[j]
# 
# ***************** R[i] Here we ask if we pick y what
# ********** R[j]        x should we have so (x,y) is
#                        sorted, so x are similarly 
# the numbers from 1 to R[j] - 1:
# P(x < y) = (R[j]-1)/2R[i] so the desired probability
# is P(x > y) = 1 - P(x < y) - P(x = y) = ...
# = 1 - (R[j] + 1)/2R[i]
# To summarize:
# P[ij] := P(p[i] > p[j]) =
#  1) (R[i]-1)/2R[j], if R[i] <= R[j]
#  2) 1 -(R[j] + 1)/2R[i], if R[i] > R[j]
# E[I] = sum( 1 <= i < j <= n ) P[ij]
######################################################
from decimal import Decimal, getcontext, ROUND_HALF_EVEN
######################################################
# If you look at that problem statistics it's:
# 678 / 2821, that is 678 out of 2821 submissions the
# reason is the nasty( wtf, it sucks! ) rounding used
# so I had to switch to python even the llms couldn't
# figure it out:), thats GPT code:
def pusk():
    getcontext().prec = 80

    n = int(input())
    R = list(map(int, input().split()))

    P = Decimal(0)

    for i in range(n - 1):
        for j in range(i + 1, n):
            a = Decimal(R[i])
            b = Decimal(R[j])

            if R[i] <= R[j]:
                P += (a - 1) / (2 * b)
            else:
                P += 1 - (b + 1) / (2 * a)

    result = P.quantize(Decimal("0.000001"),
                        rounding=ROUND_HALF_EVEN)
    print(result)
######################################################
######################################################
if __name__ == "__main__":
    pusk()
######################################################
######################################################
######################################################
######################################################
######################################################
######################################################
######                                          ######
###### Inversion Probability                    ######
######                                          ######
###### An array has n integers     x1,x2,...,xn,######
###### and each of them has been       randomly ######
###### chosen between 1 and ri. An inversion is ######
###### a pair (a,b) where a<b and xa>xb.   What ######
###### is the  expected number of inversions in ######
###### the array?                               ######
######                                          ######
###### [ Input ] The first input  line contains ######
###### an integer n: the size of  the array.The ######
###### second line contains n          integers ######
###### r1,r2,...,rn: the  range of     possible ######
###### values for each           array position.######
######                                          ######
###### [ Output ] Print the expected  number of ######
###### inversions rounded to six decimal places ######
###### (rounding                   alf to even).######
######                                          ######
###### [ Constraints ]                          ######
###### 1 <= n <= 100                            ######
###### 1 <= r <= 100                            ######
######                                          ######
###### [ Example ]                              ######
###### Input:                                   ######
###### 3                                        ######
###### 5 2 7                                    ######
######                                          ######
###### Output:                                  ######
###### 1.057143                                 ######
######                                          ######
######################################################
######################################################
######################################################
######################################################
# log: 私たちは生きている、だから笑う。
#
# Before one year or smth one journalist was wondering
# why the teenagers from so called locals are coming
# from good and wealthy families, regarding the rising
# violence between young people here, and one criminal
# psychologist has suggested quite a global solution
# namely COVID! Yea it sounds funny, but I agree in
# one thing that the problem is global cos we see
# rising violence everywhere, my explanation is that
# good and bad are flipped: bad is considered good and
# vice versa; for example the victory/peace sign now
# is flipped and means weakness like a woman or rabbit
# who is very afraid as opposite to the middle finger
# sign. The peace symbol now means not potent bad
# coward etc, for example one of the reasons Putin has
# started the war is exactly this cos this signals
# that he is very potent masculine etc. and the
# opposite of bad is good ryte?
