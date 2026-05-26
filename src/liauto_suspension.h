#ifndef LIAUTO_SUSPENSION_H
#define LIAUTO_SUSPENSION_H

#include "uds_client.h"
#include <array>

class LiAutoSuspension {
public:
    LiAutoSuspension(UDSClient& uds);
    
    bool activateJackMode();
    bool deactivateJackMode();
    std::array<int, 4> readHeights();
    bool calibrateHeightSensors();
    bool clearSuspensionDTCs();
    bool isJackModeActive();
    
private:
    UDSClient& m_uds;
};

#endif // LIAUTO_SUSPENSION_H