#FLAGS=-Wall -Winline -O3
FLAGS=-Wall -Winline -O3 -funroll-loops
#FLAGS=-g -Wall -pg
#FLAGS=-g
#CC=gcc

all: CVB	
CVB: CVB.c CVB.h model_details.o ode.o statistics.o random.o random.h 
	${CC} ${FLAGS} CVB.c random.o model_details.o ode.o statistics.o -o CVB -lm
model_details.o: model_details.c model_details.h random.o 
	${CC} ${FLAGS} -c model_details.c random.o -o model_details.o
ode.o: ode.c ode.h model_details.h model_details.o random.o
	${CC} ${FLAGS} -c ode.c model_details.o random.o -o ode.o
random.o: random.c random.h
	${CC} ${FLAGS} -c random.c -o random.o
statistics.o: statistics.c statistics.h model_details.h 
	${CC} ${FLAGS} -c statistics.c -o statistics.o
clean:
	rm -f core *~ *.o  gmon.out *.tmp.* *.out *.dat
binclean: clean
	rm -f CVB
