.PHONY: all clean

all: istream-test
	./istream-test

clean:
	rm -f istream-test
