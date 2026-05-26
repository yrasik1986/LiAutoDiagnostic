#ifndef UDS_CLIENT_H
#define UDS_CLIENT_H

#include "can_interface.h"
#include <cstdint>
#include <vector>

class UDSClient {
public:
    UDSClient(CANInterface& can);
    
    bool setDiagnosticSession(uint8_t session_type);
    std::vector<uint8_t> readDataByIdentifier(uint16_t did);
    bool writeDataByIdentifier(uint16_t did, const std::vector<uint8_t>& value);
    bool startRoutine(uint16_t routine_id);
    std::vector<uint8_t> readDTCs();
    bool clearDTCs();
    
private:
    CANInterface& m_can;
    uint32_t m_diagnosticId = 0x7DF;
    uint32_t m_responseId = 0x7E8;
};

#endif // UDS_CLIENT_H