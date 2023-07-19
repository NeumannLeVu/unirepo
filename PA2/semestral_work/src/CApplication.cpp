#include "CApplication.h"
#include <iostream>
#include <string>

CApplication::CApplication()
{
  m_cmdList = {{"help",[](CCommand &cmd)->bool{CCommand::help(); return true;}},
               {"load",[](CCommand &cmd)->bool{return cmd.load();}},
               {"save",[](CCommand &cmd)->bool{return cmd.save();}},
               {"create",[](CCommand &cmd)->bool{return cmd.create();}},
               {"print",[](CCommand &cmd)->bool{return cmd.print();}},
               {"del",[](CCommand &cmd)->bool{return cmd.del();}},
               {"add",[](CCommand &cmd)->bool{return cmd.add();}},
               {"sub",[](CCommand &cmd)->bool{return cmd.sub();}},
               {"mul",[](CCommand &cmd)->bool{return cmd.mul();}},
               {"tra",[](CCommand &cmd)->bool{return cmd.tra();}},
               {"mer",[](CCommand &cmd)->bool{return cmd.mer();}},
               {"spl",[](CCommand &cmd)->bool{return cmd.spl();}},
               {"gem",[](CCommand &cmd)->bool{return cmd.gem();}},
               {"rank",[](CCommand &cmd)->bool{return cmd.rank();}},
               {"det",[](CCommand &cmd)->bool{return cmd.det();}},
               {"inv",[](CCommand &cmd)->bool{return cmd.inv();}},
               {"commands",[](CCommand &cmd)->bool{CCommand::commands(); return true;}},
               {"matrices",[](CCommand &cmd)->bool{cmd.matrices(); return true;}},
               {"quit",[](CCommand &cmd)->bool{return CCommand::quit();}}};
}

/* the program end with the command quit or EOF
 * that returns running to false */
void CApplication::run()
{
  bool running = true;

  CCommand::help();
  while(running)
  {
    std::cin >> m_userCmd;
    if (std::cin.eof())
      running = m_cmdList["quit"](m_cmd);
    else if (m_cmdList.find(m_userCmd) != m_cmdList.end())
      running = m_cmdList[m_userCmd](m_cmd);
    else
      std::cout << "Invalid command!\nTry \"help\" command for guidance!\n" << std::endl;
  }
}
