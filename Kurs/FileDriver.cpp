#include "FileDriver.h"



FileDriver::~FileDriver()
{
    while (!sources.empty())
    {
        detach();
    }
}

void FileDriver::attach(InputSource* source)
{
    if (source != nullptr)
    {
        sources.push_back({ source, false });
    }
}

bool FileDriver::open(const char* filename, SourceType type, FileMode mode)
{
    InputSource* source = nullptr;

    if (type == Unbuffered)
    {
        source = new CrtDescriptorSource();
    }
    else if (type == Buffered)
    {
        source = new CFileSource();
    }
    else if (type == CppStream)
    {
        source = new CppStreamSource();
    }
    else
    {
        return false;
    }

    if (!source->open(filename, mode))
    {
        delete source;
        return false;
    }

    sources.push_back({ source, true });

    return true;
}

void FileDriver::detach()
{
    if (!sources.empty())
    {
        SourceFrame last = sources.back();

        if (last.owner)
        {
            last.source->close();
            delete last.source;
        }

        sources.pop_back();
    }
}

void FileDriver::close()
{
    if (!sources.empty())
    {
        SourceFrame last = sources.back();

        last.source->close();

        if (last.owner)
        {
            delete last.source;
        }

        sources.pop_back();
    }
}

int FileDriver::read(char* symbols, int size)
{
    if (!sources.empty())
    {
        InputSource* last = sources.back().source;
        int count = last->read(symbols, size);

        if (count == 0)
        {
            detach();
        }

        return count;
    }

    return 0;
}

int FileDriver::read(int& value)
{
    char symbol;
    value = 0;
    bool found = false;
    bool negative = false;
    int count;

    while ((count = readChar(&symbol)) == 1)
    {
        if (symbol >= '0' && symbol <= '9')
        {
            value = value * 10 + (symbol - 48);
            found = true;
        }
        else if (symbol == '-' && !found)
        {
            negative = true;
        }
        else if (found)
        {
            break;
        }
    }

    if (count == -1)
    {
        return -1;
    }

    if (found)
    {
        if (negative)
        {
            value = -value;
        }

        return 1;
    }

    return 0;
}

int FileDriver::read(float& value)
{
    char symbol;
    value = 0;
    bool found = false;
    bool drobniy = false;
    float delitel = 10;
    int count;
    bool negative = false;

    while ((count = readChar(&symbol)) == 1)
    {
        if (symbol >= '0' && symbol <= '9')
        {
            if (!drobniy)
            {
                value = value * 10 + (symbol - '0');
            }
            else
            {
                value = value + (symbol - '0') / delitel;
                delitel = delitel * 10;
            }

            found = true;
        }
        else if (symbol == '-' && !found && !drobniy)
        {
            negative = true;
        }
        else if (symbol == '.' && !drobniy)
        {
            drobniy = true;
        }
        else if (found)
        {
            break;
        }
    }

    if (count == -1)
    {
        return -1;
    }

    if (found)
    {
        if (negative)
        {
            value = -value;
        }

        return 1;
    }

    return 0;
}

int FileDriver::read(double& value)
{
    char symbol;
    value = 0;
    bool found = false;
    bool drobniy = false;
    double delitel = 10;
    int count;
    bool negative = false;

    while ((count = readChar(&symbol)) == 1)
    {
        if (symbol >= '0' && symbol <= '9')
        {
            if (!drobniy)
            {
                value = value * 10 + (symbol - '0');
            }
            else
            {
                value = value + (symbol - '0') / delitel;
                delitel = delitel * 10;
            }

            found = true;
        }
        else if (symbol == '-' && !found && !drobniy)
        {
            negative = true;
        }
        else if (symbol == '.' && !drobniy)
        {
            drobniy = true;
        }
        else if (found)
        {
            break;
        }
    }

    if (count == -1)
    {
        return -1;
    }

    if (found)
    {
        if (negative)
        {
            value = -value;
        }

        return 1;
    }

    return 0;
}

int FileDriver::readChar(char* symbol)
{
    return read(symbol, 1);
}

void FileDriver::reset()
{
    if (!sources.empty())
    {
        InputSource* last = sources.back().source;
        last->reset();
    }
}

bool FileDriver::eof() const
{
    return sources.empty();
}