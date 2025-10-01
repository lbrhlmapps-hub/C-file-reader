CC = cl
TARGET = text_analyzer.exe
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
    $(CC) $(SRC) /Fe$(TARGET)

clean:
    del $(TARGET) *.obj