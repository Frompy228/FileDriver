#include "FileDriver.h"
#include <cctype>
#include <climits>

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

void FileDriver::attach(std::unique_ptr<InputSource> source)
{
    if (source != nullptr)
    {
        sources.push_back(std::move(source));
    }
}

bool FileDriver::open(const std::string& filename, SourceType type, FileMode mode)
{
    std::unique_ptr<InputSource> source = CreateSource(type);

    if (!source || !source->open(filename, mode))
    {
        return false;
    }

    attach(std::move(source));
    return true;
}

void FileDriver::detach()
{
    if (!sources.empty())
    {
        sources.pop_back();
    }
}

void FileDriver::close()
{
    detach();
}

int FileDriver::read(void* buf, const std::size_t size)
{
    if (size == 0)
    {
        return 0;
    }

    if (buf == nullptr || size > INT_MAX)
    {
        return -1;
    }

    if (!sources.empty())
    {
        InputSource* last = sources.back().get();
        int count = last->read(buf, size);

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

    if (sources.back()->getMode() == Binary)
    {
        int temp;

        int count = read(&temp, sizeof(temp));

        if (count == 0)
        {
            return 0;
        }

        if (count != static_cast<int>(sizeof(temp)))
        {
            return -1;
        }

        value = temp;

        return 1;
    }

    char symbol;
    value = 0;
    bool found = false;
    bool negative = false;
    int count;

    while ((count = readChar(symbol)) == 1)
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

    if (sources.back()->getMode() == Binary)
    {
        float temp;

        int count = read(&temp, sizeof(temp));

        if (count == 0)
        {
            return 0;
        }

        if (count != static_cast<int>(sizeof(temp)))
        {
            return -1;
        }

        value = temp;

        return 1;
    }

    char symbol;
    value = 0;
    bool found = false;
    bool drobniy = false;
    float delitel = 10;
    int count;
    bool negative = false;

    while ((count = readChar(symbol)) == 1)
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

    if (sources.back()->getMode() == Binary)
    {
        double temp;

        int count = read(&temp, sizeof(temp));

        if (count == 0)
        {
            return 0;
        }

        if (count != static_cast<int>(sizeof(temp)))
        {
            return -1;
        }

        value = temp;

        return 1;
    }

    char symbol;
    value = 0;
    bool found = false;
    bool drobniy = false;
    double delitel = 10;
    int count;
    bool negative = false;

    while ((count = readChar(symbol)) == 1)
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

int FileDriver::readChar(char& symbol)
{
    return read(&symbol, 1);
}

void FileDriver::reset()
{
    if (!sources.empty())
    {
        InputSource* last = sources.back().get();
        last->reset();
    }
}

bool FileDriver::eof() const
{
    return sources.empty();
}
