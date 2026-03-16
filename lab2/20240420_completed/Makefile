CC=g++
SRC=main.cpp
OUT=Lab2

all:
	$(CC) $(SRC) -o $(OUT)

run:
	chmod 755 verifier
	time ./$(OUT) input.txt
	./verifier input.txt output.txt

run2:
	chmod 755 verifier
	time ./$(OUT) input2.txt.hgr
	./verifier input2.txt.hgr output.txt
run3:
	chmod 755 verifier
	time ./$(OUT) input3.txt.hgr
	./verifier input3.txt.hgr output.txt

clean:
	rm -f $(OUT)