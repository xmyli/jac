CC = clang++
CCFLAGS = \
	-fsanitize=address,undefined \
	-std=c++20 \
	-O2 \
	-Wall \
	-Wextra

SRC_DIR = src
SRC = \
	$(wildcard $(SRC_DIR)/*.cpp)

build/jac: $(SRC)
	$(CC) $(CCFLAGS) $(SRC) -o build/jac

.PHONY: test

test:
	make build/jac
	./build/jac test/legal/a.jac
	./build/jac test/legal/b.jac
	./build/jac test/legal/c.jac
	./build/jac test/legal/d.jac
	./build/jac test/legal/e.jac
	./build/jac test/legal/f.jac
	./build/jac test/legal/g.jac
	./build/jac test/legal/h.jac
	./build/jac test/legal/i.jac
	./build/jac test/legal/j.jac
	./build/jac test/legal/k.jac
	./build/jac test/legal/l.jac
	./build/jac test/legal/m.jac
	./build/jac test/legal/n.jac
	./build/jac test/legal/o.jac
	./build/jac test/legal/p.jac
	./build/jac test/legal/q.jac
	./build/jac test/legal/r.jac
	./build/jac test/legal/s.jac
	./build/jac test/legal/t.jac
	echo "TESTS PASSED"
