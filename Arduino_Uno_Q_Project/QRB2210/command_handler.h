#ifndef __COMMAND_HANDLER_H__
#define __COMMAND_HANDLER_H__

#include <string>

// Parse JSON command string and trigger corresponding RPC actions
void Command_HandleIncoming(const std::string &topic, const std::string &payload);

#endif /* __COMMAND_HANDLER_H__ */
