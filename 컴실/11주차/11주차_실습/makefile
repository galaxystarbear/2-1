cc= gcc
target = createmaze
objects=createmaze.o

$(target): $(objects)
	$(cc) -o $(target) $(objects)

.PHONY : clean
clean:
	rm $(target) $(objects) maze.maz