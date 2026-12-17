CXXFLAGS += -Wall -Wextra -std=c++14

run: paint
	@./paint

OBJS := main.o points.o pt.o rect.o polygon.o moved.o

clean:
	@$(RM) -rf paint $(OBJS)

$(OBJS): shapes.h

paint: $(OBJS)
	$(CXX) $^ -o $@
