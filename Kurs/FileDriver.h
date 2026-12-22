#pragma once
#include "InputSource.h"
#include <vector>

enum SourceType
{
    Unbuffered,
    Buffered,
    CppStream
};

struct SourceFrame
{
    InputSource* source;
    bool owner;
};

class FileDriver
{
private:
    std::vector<SourceFrame> sources;

public:
    ~FileDriver();

    bool open(const char* filename, SourceType type, FileMode mode = Text);
    void close();

    void attach(InputSource* source);
    void detach();

    int read(char* symbols, int size);
    int read(int& value);
    int read(float& value);
    int read(double& value);
    int readChar(char* symbol);
    bool eof() const;
    void reset();
};