CC=g++
ADDR = /uhome/chome/2024EDA/2024EDA024/lab1/cudd-3.0.0
SRC=main.cpp
OUT=Lab1

all: $(OUT)

$(OUT): $(SRC)
	g++ -I $(ADDR)/cudd -I $(ADDR)/util -I $(ADDR) $(SRC) $(ADDR)/cudd/.libs/libcudd.a -lm -O3 -o Lab1


run: $(OUT)
	./$(OUT) case1.txt output1.txt
	cat output1.txt
	./$(OUT) case2.txt output2.txt
	cat output2.txt
	./$(OUT) case3.txt output3.txt
	cat output3.txt

clean:
	rm -f $(OUT)