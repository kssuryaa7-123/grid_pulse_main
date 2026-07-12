#include "command_handler.h"
#include "rpc_client.h"
#include <cjson/cJSON.h>
#include <iostream>

void Command_HandleIncoming(const std::string &topic, const std::string &payload) {
    (void)topic;
    std::cout << "[COMMAND] Received: " << payload << std::endl;

    cJSON *root = cJSON_Parse(payload.c_str());
    if (!root) {
        std::cerr << "[COMMAND] ERROR: Failed to parse JSON command!" << std::endl;
        return;
    }

    cJSON *cmd_item = cJSON_GetObjectItem(root, "command");
    if (!cmd_item || !cJSON_IsString(cmd_item)) {
        std::cerr << "[COMMAND] ERROR: Command key is missing or not a string!" << std::endl;
        cJSON_Delete(root);
        return;
    }

    std::string command = cmd_item->valuestring;

    if (command == "ResetTrip") {
        cJSON *phase_item = cJSON_GetObjectItem(root, "phase");
        int phase = -1; // Default: Reset all phases
        if (phase_item && cJSON_IsNumber(phase_item)) {
            phase = phase_item->valueint;
        }
        std::cout << "[COMMAND] Action: ResetTrip phase=" << phase << std::endl;
        bool res = RPC_ResetTrip(phase);
        std::cout << "[COMMAND] RPC Result: " << (res ? "Success" : "Failed") << std::endl;
    } 
    else if (command == "TripPhase") {
        cJSON *phase_item = cJSON_GetObjectItem(root, "phase");
        if (phase_item && cJSON_IsNumber(phase_item)) {
            int phase = phase_item->valueint;
            std::cout << "[COMMAND] Action: TripPhase phase=" << phase << std::endl;
            bool res = RPC_TripPhase(phase);
            std::cout << "[COMMAND] RPC Result: " << (res ? "Success" : "Failed") << std::endl;
        } else {
            std::cerr << "[COMMAND] ERROR: TripPhase requires numerical 'phase' parameter!" << std::endl;
        }
    } 
    else if (command == "SetHealthState") {
        cJSON *state_item = cJSON_GetObjectItem(root, "state");
        if (state_item && cJSON_IsNumber(state_item)) {
            int state = state_item->valueint;
            std::cout << "[COMMAND] Action: SetHealthState state=" << state << std::endl;
            bool res = RPC_SetHealthState(state);
            std::cout << "[COMMAND] RPC Result: " << (res ? "Success" : "Failed") << std::endl;
        } else {
            std::cerr << "[COMMAND] ERROR: SetHealthState requires numerical 'state' parameter!" << std::endl;
        }
    }
    else if (command == "EnableProtection") {
        cJSON *enable_item = cJSON_GetObjectItem(root, "enable");
        if (enable_item && cJSON_IsBool(enable_item)) {
            bool enable = cJSON_IsTrue(enable_item);
            std::cout << "[COMMAND] Action: EnableProtection enable=" << enable << std::endl;
            bool res = RPC_EnableProtection(enable);
            std::cout << "[COMMAND] RPC Result: " << (res ? "Success" : "Failed") << std::endl;
        } else {
            std::cerr << "[COMMAND] ERROR: EnableProtection requires boolean 'enable' parameter!" << std::endl;
        }
    }
    else if (command == "SetThreshold") {
        cJSON *type_item = cJSON_GetObjectItem(root, "type");
        cJSON *limit_item = cJSON_GetObjectItem(root, "limit");
        if (type_item && cJSON_IsNumber(type_item) && limit_item && cJSON_IsNumber(limit_item)) {
            int type = type_item->valueint;
            float limit = limit_item->valuedouble;
            std::cout << "[COMMAND] Action: SetThreshold type=" << type << " limit=" << limit << std::endl;
            bool res = RPC_SetThreshold(type, limit);
            std::cout << "[COMMAND] RPC Result: " << (res ? "Success" : "Failed") << std::endl;
        } else {
            std::cerr << "[COMMAND] ERROR: SetThreshold requires numerical 'type' and 'limit' parameters!" << std::endl;
        }
    }
    else {
        std::cerr << "[COMMAND] ERROR: Unknown command: " << command << std::endl;
    }

    cJSON_Delete(root);
}
