#include "Logger.h"
#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <algorithm>
#include <time.h>
#include <thread>

#pragma region Error Codes
enum class ErrorCode : int {
    NoError = 0,
    MessageNull = -1,
    FileNull = -2,
    Generic = -3
};
#pragma endregion

#pragma region Logger
// Initialize Logger with a file name to use.
Logger::Logger(std::string fileName) :
    m_fileName(fileName),
    m_lastError((int)ErrorCode::NoError) {

    try
    {
        // Open the file stream.
        OpenFile(m_fileName);
    }
    catch(const std::ios_base::failure& e)
    {
        std::cerr << e.what() << '\n';
        m_lastError = (int)ErrorCode::FileNull;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        m_lastError = (int)ErrorCode::Generic;
    }
}

// Deconstructor: Closes the file and clears the last error.
Logger::~Logger() {

    for (auto& stream : m_fileStreams) {
        stream.close();
    }
    m_lastError = (int)ErrorCode::NoError;
}

// Log: Logs a message to the file.
void Logger::Log(const char* message) {

    if (message == nullptr) {
        m_lastError = (int)ErrorCode::MessageNull;
        std::cerr << "Null message." << std::endl;
        return;
    }

    std::lock_guard lock(m_logMutex); // Lock mutex

    if ((m_maxSize > 0 &&
        m_fileStream.tellp() >= m_maxSize) ||
        !m_fileStream.is_open())
    {
        if (!OpenFile(m_fileName)) {

            m_lastError = (int)ErrorCode::FileNull;
            return;
        }
        
        InternalLog(m_fileStream, message);
    }


    for (auto& stream : m_fileStreams) {

        if (stream.is_open()) {

            InternalLog(stream, message);
        }
    }
    
    m_lastError = (int)ErrorCode::NoError;
}

void Logger::Log(const std::string message) {

    Log(message.data());
}

// Log: Logs a message to a given file, adding it to the list if necessary.
void Logger::Log(const std::string fileName, const std::string message) {

    if (m_fileStream.is_open()) {

        AddFile(fileName);
    } else {

        OpenFile(fileName);
    }
    Log(message);
}

// Log: Logs a message to the file.
void Logger::Log(const std::stringstream& message) {

    Log(message.str());
}

// Log: Logs a message to the file stream with a specific format. Assume stream is open.
void Logger::InternalLog(std::fstream &stream, const std::string message)
{
    std::stringstream msg;
    if (m_logFormat.Timestamp()) {
        auto time = std::time(nullptr);
        msg << time << ": ";
    }
    if (m_logFormat.Level()) {
        msg << (int)m_level << " - ";
    }
    if (m_logFormat.ThreadID()) {
        msg << "PID: " << std::this_thread::get_id() << " - ";
    }
    msg << message << std::endl;
    stream << msg.str();
    m_currentSize += msg.str().size();
}

// OpenFile: Safely opens a singular file for logging.
bool Logger::OpenFile(std::string fileName) {

    if (m_fileStream.is_open()) {
        m_fileStream.close();
    }
    if (m_fileName == fileName) {
        m_fileName += std::to_string(++m_numFiles);
    }
    m_fileName = fileName;
    if (m_fileName.find(".log") == std::string::npos) {
        m_fileName += ".log";
    }
    m_fileStream.open(m_fileName, std::ios::out | std::ios::app);
    m_lastError = (int)ErrorCode::NoError;

    return m_fileStream.is_open();
}

void Logger::AddFile(std::string fileName) {
    
    if (m_fileStream.is_open()) {
        std::fstream file(fileName, std::ios::out | std::ios::app);
        m_fileStreams.push_back(std::move(file));
        m_fileNames.push_back(fileName);
        m_numConcurrentFiles++;
        m_numFiles++;
    } else {

        OpenFile(fileName);
    }
}

void Logger::CloseFile(std::string fileName) {

    auto& it = std::find(m_fileStreams.begin(), m_fileStreams.end(), fileName);
    if (it != m_fileStreams.end()) {
        it->close();
    }
}

// SetMaxSize: Sets the maximum size of the log file.
void Logger::SetMaxSize(int maxSize) {

    m_maxSize = maxSize;
}

// SetLevel: Sets the logging level.
void Logger::SetLevel(Level level) {

    m_level = level;
}

// SetFormat: Sets the logging format.
void Logger::SetLogFormat(bool timestamp, bool level, bool threadID) {
    
    m_logFormat.SetTimestamp(timestamp);
    m_logFormat.SetLevel(level);
    m_logFormat.SetThreadID(threadID);
}
#pragma endregion

