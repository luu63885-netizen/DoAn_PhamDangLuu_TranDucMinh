CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2 -Iinclude
SRC      = $(wildcard src/*.cpp)
OBJ      = $(patsubst src/%.cpp,build/%.o,$(SRC))
LIB_OBJ  = $(filter-out build/main.o,$(OBJ))
TARGET   = build/quanlythuvien

TESTS    = build/tests/test_tuan3_7 build/tests/test_tichhop \
           build/tests/test_trie build/tests/run_sach_docgia

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp include/thuvien.h include/Trie.h | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/tests:
	mkdir -p build/tests

build/tests/test_tuan3_7: tests/test_tuan3_7.cpp $(LIB_OBJ) | build/tests
	$(CXX) $(CXXFLAGS) -o $@ $^

build/tests/test_tichhop: tests/test_tichhop.cpp $(LIB_OBJ) | build/tests
	$(CXX) $(CXXFLAGS) -o $@ $^

build/tests/test_trie: tests/test_trie.cpp $(LIB_OBJ) | build/tests
	$(CXX) $(CXXFLAGS) -o $@ $^

build/tests/run_sach_docgia: tests/run_sach_docgia.cpp tests/test_sach.cpp tests/test_docgia.cpp $(LIB_OBJ) | build/tests
	$(CXX) $(CXXFLAGS) -o $@ $^

build:
	mkdir -p build

# Test chay trong tests/sandbox de khong ghi de du lieu that trong data/
test: $(TESTS)
	mkdir -p tests/sandbox/data
	cd tests/sandbox && rc=0; \
	for t in $(addprefix ../../,$(TESTS)); do \
	  echo "== $$t"; $$t || rc=1; \
	done; \
	cd ../.. && rm -rf tests/sandbox; exit $$rc

clean:
	rm -rf build tests/sandbox

.PHONY: all test clean
