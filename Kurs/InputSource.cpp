#define _CRT_SECURE_NO_WARNINGS
#include "InputSource.h"
#include <io.h>
#include <fcntl.h>
#include <utility>
#include <climits>

CrtDescriptorSource::~CrtDescriptorSource()
{
    close();
}

CrtDescriptorSource::CrtDescriptorSource(int fd_opened, FileMode mode)
{
    fileMode = mode;
    fd = fd_opened;
}

bool CrtDescriptorSource::open(const std::string& filename, FileMode mode)
{
    if (fd != -1)
    {
        return false;
    }

    fileMode = mode;

    if (mode == Binary)
    {
        fd = _open(filename.c_str(), _O_RDONLY | _O_BINARY);
    }
    else
    {
        fd = _open(filename.c_str(), _O_RDONLY | _O_TEXT);
    }

    if (fd != -1)
    {
        return true;
    }

    return false;
}

int  CrtDescriptorSource::read(void* buf, const std::size_t size)
{
    if (size == 0)
    {
        return 0;
    }

    if (buf == nullptr || size > INT_MAX)
    {
        return -1;
    }

    if (fd == -1)
    {
        return -1;
    }

    return _read(fd, buf, static_cast<unsigned int>(size));
}

void CrtDescriptorSource::close()
{
    if (fd != -1)
    {
        _close(fd);
    }
    fd = -1;
}

void CrtDescriptorSource::reset()
{
    if (fd != -1)
    {
        _lseek(fd, 0, SEEK_SET);
    }
}

CFileSource::~CFileSource()
{
    close();
}

CFileSource::CFileSource(FILE* file_opened, FileMode mode)
{
    fileMode = mode;
    file = file_opened;
}

bool CFileSource::open(const std::string& filename, FileMode mode)
{

    if (file != NULL)
    {
        return false;
    }

    fileMode = mode;

    if (mode == Binary)
    {
        file = fopen(filename.c_str(), "rb");
    }
    else
    {
        file = fopen(filename.c_str(), "r");
    }

    if (file != NULL)
    {
        return true;
    }

    return false;
}

int  CFileSource::read(void* buf, const std::size_t size)
{
    if (size == 0)
    {
        return 0;
    }

    if (buf == nullptr || size > INT_MAX)
    {
        return -1;
    }

    if (file == NULL)
    {
        return -1;
    }

    int prochel = static_cast<int>(fread(buf, 1, size, file));

    if (ferror(file))
    {
        return -1;
    }

    return prochel;
}

void CFileSource::close()
{
    if (file != NULL)
    {
        fclose(file);
    }
    file = NULL;
}

void CFileSource::reset()
{
    if (file != nullptr)
    {
        fseek(file, 0, SEEK_SET);
    }
}

CppStreamSource::~CppStreamSource()
{
    close();
}

CppStreamSource::CppStreamSource(std::ifstream& file_opened, FileMode mode)
{
    fileMode = mode;
    OwnFile = std::move(file_opened);
}

bool CppStreamSource::open(const std::string& filename, FileMode mode)
{

    if (OwnFile.is_open())
    {
        return false;
    }

    fileMode = mode;

    if (mode == Binary)
    {
        OwnFile.open(filename, std::ios::in | std::ios::binary);
    }
    else
    {
        OwnFile.open(filename, std::ios::in);
    }

    return OwnFile.is_open();

}

int  CppStreamSource::read(void* buf, const std::size_t size)
{
    if (size == 0)
    {
        return 0;
    }

    if (buf == nullptr || size > INT_MAX)
    {
        return -1;
    }

    if (OwnFile.is_open() == 0)
    {
        return -1;
    }

    OwnFile.read(static_cast<char*>(buf), size);

    int prochel = static_cast<int>(OwnFile.gcount());

    if (OwnFile.bad())
    {
        return -1;
    }

    return prochel;
}

void CppStreamSource::close()
{
    if (OwnFile.is_open())
    {
        OwnFile.close();
    }
}

void CppStreamSource::reset()
{
    OwnFile.clear();
    OwnFile.seekg(0, std::ios::beg);
}
