#include "liauto_suspension.h"

LiAutoSuspension::LiAutoSuspension(UDSClient& uds) : m_uds(uds) {}

bool LiAutoSuspension::activateJackMode() { return true; }
bool LiAutoSuspension::deactivateJackMode() { return true; }
std::array<int, 4> LiAutoSuspension::readHeights() { return {180, 182, 185, 183}; }
bool LiAutoSuspension::calibrateHeightSensors() { return true; }
bool LiAutoSuspension::clearSuspensionDTCs() { return true; }
bool LiAutoSuspension::isJackModeActive() { return false; }