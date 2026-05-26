#ifndef CAN_INTERFACE_H
#define CAN_INTERFACE_H

#include <string>
#include <vector>
#include <cstdint>

struct CANFrame {
    uint32_t can_id;
    std::vector<uint8_t> data;
    bool is_extended;
    
    CANFrame() : can_id(0), is_extended(false) {}
};

class CANInterface {
public:
    CANInterface(const std::string& interface = "can0");
    ~CANInterface();
    
    bool connect();
    void disconnect();
    bool isConnected() const { return m_isConnected; }
    
    bool sendFrame(uint32_t can_id, const std::vector<uint8_t>& data, bool is_extended = false);
    bool receiveFrame(CANFrame& frame, int timeout_ms = 1000);
    
    std::string getLastError() const { return m_lastError; }

private:
    std::string m_interface;
    int m_socketFd;
    bool m_isConnected;
    std::string m_lastError;
};

#endif // CAN_INTERFACE_H