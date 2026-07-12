#include "rpc_client.h"
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <iostream>
#include <vector>
#include <unistd.h>  // for access()

bool RPC_Init(void) {
    // Use access() — fopen() cannot open Unix domain socket files
    if (access("/run/arduino-router.sock", F_OK) == 0) return true;
    if (access("/var/run/arduino-router.sock", F_OK) == 0) return true;
    return false;
}

#include <spawn.h>
#include <sys/wait.h>
#include <fcntl.h>

static std::string exec_cli(const std::string& method, const std::string& args = "") {
    int pipefd[2];
    if (pipe(pipefd) < 0) return "";

    posix_spawn_file_actions_t actions;
    if (posix_spawn_file_actions_init(&actions) != 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return "";
    }

    // Dup write end to stdout in child, close read end
    posix_spawn_file_actions_adddup2(&actions, pipefd[1], STDOUT_FILENO);
    posix_spawn_file_actions_addclose(&actions, pipefd[0]);
    posix_spawn_file_actions_addclose(&actions, pipefd[1]);

    // Redirect stderr to /dev/null
    posix_spawn_file_actions_addopen(&actions, STDERR_FILENO, "/dev/null", O_WRONLY, 0);

    std::string inner_cmd = "/usr/bin/arduino-router-cli " + method;
    if (!args.empty()) {
        inner_cmd += " " + args;
    }

    std::vector<std::string> argv_strs = {
        "/usr/bin/script",
        "-q",
        "-c",
        inner_cmd,
        "/dev/null"
    };

    std::vector<char*> argv;
    for (auto& s : argv_strs) {
        argv.push_back(&s[0]);
    }
    argv.push_back(nullptr);

    pid_t pid;
    extern char **environ;
    if (posix_spawn(&pid, "/usr/bin/script", &actions, nullptr, argv.data(), environ) != 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        posix_spawn_file_actions_destroy(&actions);
        return "";
    }

    // Close write end in parent so we get EOF on read
    close(pipefd[1]);

    char buffer[256];
    std::string result = "";
    ssize_t bytes_read;
    while ((bytes_read = read(pipefd[0], buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';
        result += buffer;
    }

    close(pipefd[0]);
    posix_spawn_file_actions_destroy(&actions);

    int status;
    waitpid(pid, &status, 0);

    // Strip trailing newline
    if (!result.empty() && result[result.length() - 1] == '\n') {
        result.erase(result.length() - 1);
    }
    return result;
}

// Extracts the returned payload value from the arduino-router-cli response output format
static std::string extract_value(const std::string &output) {
    std::string prefix = "Got RPC response: ";
    size_t pos = output.find(prefix);
    if (pos == std::string::npos) {
        return "";
    }
    
    std::string val = output.substr(pos + prefix.length());
    // Trim quotes if the output is serialized as a string
    if (!val.empty() && val[0] == '"') {
        size_t end_quote = val.find('"', 1);
        if (end_quote != std::string::npos) {
            val = val.substr(1, end_quote - 1);
        }
    }
    return val;
}

bool RPC_GetSensorData(MPU_SensorData &data) {
    std::string raw = exec_cli("GetSensorData");
    std::string res = extract_value(raw);
    if (res.empty() || res.find("ERROR") != std::string::npos || res.find("timeout") != std::string::npos) {
        return false;
    }

    std::stringstream ss(res);
    std::string token;
    std::vector<std::string> parts;
    while (std::getline(ss, token, ',')) {
        parts.push_back(token);
    }

    if (parts.size() < 19) return false;

    try {
        data.transformer_temp = std::stof(parts[0]);
        data.ambient_temp = std::stof(parts[1]);
        data.humidity = std::stof(parts[2]);
        data.current_r = std::stof(parts[3]);
        data.current_y = std::stof(parts[4]);
        data.current_b = std::stof(parts[5]);
        data.voltage_r = std::stof(parts[6]);
        data.voltage_y = std::stof(parts[7]);
        data.voltage_b = std::stof(parts[8]);
        data.accel_x = std::stof(parts[9]);
        data.accel_y = std::stof(parts[10]);
        data.accel_z = std::stof(parts[11]);
        data.gyro_x = std::stof(parts[12]);
        data.gyro_y = std::stof(parts[13]);
        data.gyro_z = std::stof(parts[14]);
        data.relay_r = (std::stoi(parts[15]) != 0);
        data.relay_y = (std::stoi(parts[16]) != 0);
        data.relay_b = (std::stoi(parts[17]) != 0);
        data.timestamp = std::stoul(parts[18]);
    } catch (...) {
        return false;
    }
    return true;
}

bool RPC_GetRelayStatus(bool &r, bool &y, bool &b) {
    std::string raw = exec_cli("GetRelayStatus");
    std::string res = extract_value(raw);
    if (res.empty()) return false;
    
    std::stringstream ss(res);
    std::string token;
    std::vector<std::string> parts;
    while (std::getline(ss, token, ',')) {
        parts.push_back(token);
    }
    
    if (parts.size() < 3) return false;
    
    try {
        r = (std::stoi(parts[0]) != 0);
        y = (std::stoi(parts[1]) != 0);
        b = (std::stoi(parts[2]) != 0);
    } catch (...) {
        return false;
    }
    return true;
}

int RPC_GetSystemHealth(void) {
    std::string raw = exec_cli("GetSystemHealth");
    std::string res = extract_value(raw);
    if (res.empty()) return -1;
    try {
        return std::stoi(res);
    } catch (...) {
        return -1;
    }
}

bool RPC_TripPhase(int phase) {
    std::string raw = exec_cli("TripPhase", std::to_string(phase));
    std::string res = extract_value(raw);
    return (res == "true" || res == "1");
}

bool RPC_ResetTrip(int phase) {
    std::string raw = exec_cli("ResetTrip", std::to_string(phase));
    std::string res = extract_value(raw);
    return (res == "true" || res == "1");
}

int RPC_GetHealthState(void) {
    std::string raw = exec_cli("GetHealthState");
    std::string res = extract_value(raw);
    if (res.empty()) return -1;
    try {
        return std::stoi(res);
    } catch (...) {
        return -1;
    }
}

bool RPC_SetHealthState(int state) {
    std::string raw = exec_cli("SetHealthState", std::to_string(state));
    std::string res = extract_value(raw);
    return (res == "true" || res == "1");
}

bool RPC_EnableProtection(bool enable) {
    std::string arg = enable ? "true" : "false";
    std::string raw = exec_cli("EnableProtection", arg);
    std::string res = extract_value(raw);
    return (res == "true" || res == "1");
}

bool RPC_IsProtectionEnabled(bool &enabled) {
    std::string raw = exec_cli("IsProtectionEnabled");
    std::string res = extract_value(raw);
    if (res.empty()) return false;
    enabled = (res == "true" || res == "1");
    return true;
}

bool RPC_SetThreshold(int type, float limit) {
    std::string args = std::to_string(type) + " f32:" + std::to_string(limit);
    std::string raw = exec_cli("SetThreshold", args);
    std::string res = extract_value(raw);
    return (res == "true" || res == "1");
}
