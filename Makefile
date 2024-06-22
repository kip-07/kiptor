CXX = g++
CXXFLAGS = -Wall -g -std=c++11
FLTK_FLAGS = `fltk-config --cxxflags`
FLTK_LIBS = `fltk-config --ldflags`

TARGET = fltk_text_editor
SOURCES = main.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(FLTK_FLAGS) -o $(TARGET) $(SOURCES) $(FLTK_LIBS)

clean:
	rm -f $(TARGET)

.PHONY: clean