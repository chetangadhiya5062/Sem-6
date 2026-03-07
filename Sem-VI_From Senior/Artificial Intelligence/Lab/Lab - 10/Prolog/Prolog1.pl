food(burger).
food(sandwich).
food(vadapav).
lunch(sandwich).
dinner(pizza).
meal(X) :- food(X).


studies(raj,cse).
studies(sachine,ce).
studies(john,me).
studies(marry,cse).
studies(thala,ec).

teaches(neetu.cse).
teaches(cherry,ce).
teaches(ram,me).
teaches(rahul,ec).

professor(X,Y) :- teaches(X,C),studies(Y,C).



owns(rahul,car(bmw)).
owns(reena,car(cargo)).
owns(om,car(amaze)).
owns(john,car(cargo)).
sedan(car(bmw)).
sedan(car(amaze)).
truck(car(cargo)).


min(M,N,M) :- M=<N.
min(M,N,N) :- N<M.

max(M,N,M) :- M>=N.
max(M,N,N) :- N>M.

sum(A,B,S):- S is A+B.


fact(0,1).
fact(A,B) :- A>0,C is A-1,fact(C,D),B is A*D.


