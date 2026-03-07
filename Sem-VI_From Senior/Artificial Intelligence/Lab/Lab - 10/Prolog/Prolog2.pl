go:-write('Enter two numbers'),nl,
    read(X),
    read(Y),
    com(X, Y).

com(X, Y) :-
    (X > Y -> write('X is larger');
     X =:= Y -> write('X equal Y');
     X < Y -> write('Y is larger')).

person(sachin,6,black,black).
person(ram,5.5,black,brown).
person(jenti,6.5,brown,white).

professor(jenti,associate).
professor(murji,assistant).
professor(valji,associate).
professor(kanji,assistant).
professor(premij,assistant).

position(ros,assistant_prof).

find_pos:-write('Name of person'),nl,read(X),nl,professor(X,Y),write(Y).
