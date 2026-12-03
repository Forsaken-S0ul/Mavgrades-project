CXX      ?= g++
CXXFLAGS := -std=gnu++17 -Wall -Wextra -O2
GTKCFLAGS := $(shell pkg-config --cflags gtkmm-3.0)
GTKLIBS   := $(shell pkg-config --libs gtkmm-3.0)

TARGET := mavgrades
SRCS   := main.cpp mainwindow.cpp gradedata.cpp course.cpp
OBJS   := $(SRCS:.cpp=.o)
DEPS   := $(OBJS:.o=.d)
DISTFILES := $(SRCS) 

.PHONY: all run clean dist

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(GTKLIBS)


%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(GTKCFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET) mavgrades.tar.gz

dist:
	rm -rf mavgrades_dist
	mkdir mavgrades_dist
	cp $(DISTFILES) mavgrades_dist/
	tar -czf mavgrades.tar.gz mavgrades_dist
	rm -rf mavgrades_dist
	@echo "Created mavgrades.tar.gz"

-include $(DEPS)
