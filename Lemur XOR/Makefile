TARGET = pngXOR

build: $(TARGET)

run: $(TARGET)
	./$(TARGET) lemur_ed66878c338e662d3473f0d98eedbd0d.png flag_7ae18c704272532658c10b5faad06d74.png

$(TARGET): main.cpp
	g++ main.cpp -std=c++20 -O2 -o $(TARGET)

clean: rm -f $(TARGET)
