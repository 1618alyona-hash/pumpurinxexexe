CXXFLAGS += -Wall -Wextra -std=c++14

run: paint
	@./paint

OBJS := main.o shapes.o

clean:
	@$(RM) -rf paint $(OBJS)

main.o shapes.o: shapes.h

paint: $(OBJS)
	$(CXX) $^ -o $@
