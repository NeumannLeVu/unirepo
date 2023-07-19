#pragma once
#include <map>
#include <memory>
#include <functional>
#include "CCommand.h"

/**
 * An application class for running the program
 * with a map of command class methods.
 */
class CApplication
{
  private:
    std::string m_userCmd;
    CCommand m_cmd;
    /* map of the command name and a function
     * that calls the specific command method */
    std::map<std::string,std::function<bool(CCommand&)>> m_cmdList;
  public:
    /**
     * Initialize the map of commands.
     */
    CApplication();
    /**
     * Start and run the program by reading the
     * user commands from the terminal. End by a
     * quit command or having failed read.
     */
    void run();
};
