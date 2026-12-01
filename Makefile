all: 
	gcc -ggdb -Werror -pg -Wextra -std=gnu11 -Wno-unused-result -nolibc -Wuninitialized -march=x86-64 -Wpedantic -Wall -o mikael_matias_novalinha_retornodecarro mikael_matias_novalinha_retornodecarro.c 
	rm-vf mikael_matias_novalinha_retornodecarro