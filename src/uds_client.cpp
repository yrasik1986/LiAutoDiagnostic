#include "uds_client.h"

UDSClient::UDSClient(CANInterface& can) : m_can(can) {}

bool UDSClient::setDiagnosticSession(uint8_t session_type)
{
    return false;
}

std::vector<uint8_t> UDSClient::readDataByIdentifier(uint16_t did)
{
    return {};
}

bool UDSClient::writeDataByIdentifier(uint16_t did, const std::vector<uint8_t>& value)
{
    return false;
}

bool UDSClient::startRoutine(uint16_t routine_id)
{
    return false;
}

std::vector<uint8_t> UDSClient::readDTCs()
{
    return {};
}

bool UDSClient::clearDTCs()
{
    return false;
}