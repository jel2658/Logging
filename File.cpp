#include "File.h"

File::File(std::string name) :
    m_name(name) {

    m_stream = std::fstream(m_name, std::ios::out | std::ios::app);
}

File::~File()
{
    if (m_stream.is_open())
        m_stream.close();
}

void File::Write(std::string data) {

    m_stream << data << std::endl;
}

int File::GetSize() {

    return m_fileSize;
}
