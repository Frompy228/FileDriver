#include "FileDriver.h"
#include <cctype>
#include <cstring>

namespace
{
    std::unique_ptr<InputSource> CreateSource(SourceType type)
    {
        switch (type)
        {
        case Unbuffered:
            return std::make_unique<CrtDescriptorSource>();

        case Buffered:
            return std::make_unique<CFileSource>();

        case CppStream:
            return std::make_unique<CppStreamSource>();

        default:
            return nullptr;
        }
    }
}

FileDriver::~FileDriver()
{
    while (!sources.empty())
    {
        detach();
    }
}

void FileDriver::attach(std::unique_ptr<InputSource> source, FileMode mode)
{
    if (source != nullptr)
    {
        sources.emplace_back(
            std::make_unique<SourceFrame>(std::move(source), true, mode)
        );
    }
}

bool FileDriver::open(const std::string& filename, SourceType type, FileMode mode)
{
    std::unique_ptr<InputSource> source = CreateSource(type);

    if (!source || !source->open(filename, mode))
    {
        return false;
    }

    sources.emplace_back(
        std::make_unique<SourceFrame>(std::move(source), true, mode)
    );

    return true;
}

void FileDriver::detach()
{
    if (!sources.empty())
    {
        SourceFrame* last = sources.back().get();

        if (last->owner)
        {
            last->source->close();
        }

        sources.pop_back();
    }
}

void FileDriver::close()
{
    if (!sources.empty())
    {
        SourceFrame* last = sources.back().get();

        last->source->close();

        sources.pop_back();
    }
}

int FileDriver::read(char* symbols, int size)
{
    if (!sources.empty())
    {
        InputSource* last = sources.back()->source.get();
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
    if (sources.empty())
    {
        return 0;
    }

    if (sources.back()->mode == Binary)
    {
        char buffer[sizeof(int)];

        int count = read(buffer, sizeof(int));

        if (count == 0)
        {
            return 0;
        }

        if (count != sizeof(int))
        {
            return -1;
        }

        std::memcpy(&value, buffer, sizeof(int));

        return 1;
    }

    char symbol;
    value = 0;
    bool found = false;
    bool negative = false;
    int count;

    while ((count = readChar(&symbol)) == 1)
    {
        if (std::isdigit(static_cast<unsigned char>(symbol)))
        {
            value = value * 10 + (symbol - '0');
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
    if (sources.empty())
    {
        return 0;
    }

    if (sources.back()->mode == Binary)
    {
        char buffer[sizeof(float)];

        int count = read(buffer, sizeof(float));

        if (count == 0)
        {
            return 0;
        }

        if (count != sizeof(float))
        {
            return -1;
        }

        std::memcpy(&value, buffer, sizeof(float));

        return 1;
    }

    char symbol;
    value = 0;
    bool found = false;
    bool drobniy = false;
    float delitel = 10;
    int count;
    bool negative = false;

    while ((count = readChar(&symbol)) == 1)
    {
        if (std::isdigit(static_cast<unsigned char>(symbol)))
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
    if (sources.empty())
    {
        return 0;
    }

    if (sources.back()->mode == Binary)
    {
        char buffer[sizeof(double)];

        int count = read(buffer, sizeof(double));

        if (count == 0)
        {
            return 0;
        }

        if (count != sizeof(double))
        {
            return -1;
        }

        std::memcpy(&value, buffer, sizeof(double));

        return 1;
    }

    char symbol;
    value = 0;
    bool found = false;
    bool drobniy = false;
    double delitel = 10;
    int count;
    bool negative = false;

    while ((count = readChar(&symbol)) == 1)
    {
        if (std::isdigit(static_cast<unsigned char>(symbol)))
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
        InputSource* last = sources.back()->source.get();
        last->reset();
    }
}

bool FileDriver::eof() const
{
    return sources.empty();
}