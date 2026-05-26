#include "can_interface.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <linux/can.h>
#include <linux/can/raw.h>

CANInterface::CANInterface(const std::string& interface)
    : m_interface(interface)
    , m_socketFd(-1)
    , m_isConnected(false)
{
}

CANInterface::~CANInterface()
{
    disconnect();
}

bool CANInterface::connect()
{
    m_socketFd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (m_socketFd < 0) {
        m_lastError = "socket creation failed";
        return false;
    }
    
    struct ifreq ifr;
    std::strcpy(ifr.ifr_name, m_interface.c_str());
    if (ioctl(m_socketFd, SIOCGIFINDEX, &ifr) < 0) {
        m_lastError = "ioctl SIOCGIFINDEX failed: " + std::string(strerror(errno));
        close(m_socketFd);
        m_socketFd = -1;
        return false;
    }
    
    struct sockaddr_can addr;
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    
    if (bind(m_socketFd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        m_lastError = "bind failed: " + std::string(strerror(errno));
        close(m_socketFd);
        m_socketFd = -1;
        return false;
    }
    
    m_isConnected = true;
    return true;
}

void CANInterface::disconnect()
{
    if (m_socketFd >= 0) {
        close(m_socketFd);
        m_socketFd = -1;
    }
    m_isConnected = false;
}

bool CANInterface::sendFrame(uint32_t can_id, const std::vector<uint8_t>& data, bool is_extended)
{
    if (!m_isConnected || m_socketFd < 0) {
        m_lastError = "not connected";
        return false;
    }
    
    if (data.size() > 8) {
        m_lastError = "CAN frame data too long (max 8 bytes)";
        return false;
    }
    
    struct can_frame frame;
    if (is_extended) {
        frame.can_id = can_id | CAN_EFF_FLAG;
    } else {
        frame.can_id = can_id & CAN_EFF_MASK;
    }
    frame.can_dlc = data.size();
    std::memcpy(frame.data, data.data(), data.size());
    
    int bytes_sent = write(m_socketFd, &frame, sizeof(frame));
    if (bytes_sent != sizeof(frame)) {
        m_lastError = "write failed: " + std::string(strerror(errno));
        return false;
    }
    
    return true;
}

bool CANInterface::receiveFrame(CANFrame& frame, int timeout_ms)
{
    if (!m_isConnected || m_socketFd < 0) {
        m_lastError = "not connected";
        return false;
    }
    
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    setsockopt(m_socketFd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    
    struct can_frame raw_frame;
    int bytes_read = read(m_socketFd, &raw_frame, sizeof(struct can_frame));
    
    if (bytes_read != sizeof(struct can_frame)) {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            m_lastError = "read failed: " + std::string(strerror(errno));
        }
        return false;
    }
    
    frame.can_id = raw_frame.can_id & CAN_EFF_MASK;
    frame.is_extended = (raw_frame.can_id & CAN_EFF_FLAG) != 0;
    frame.data.assign(raw_frame.data, raw_frame.data + raw_frame.can_dlc);
    
    return true;
}