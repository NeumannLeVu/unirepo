// Ukládáme jednotlivé balíčky pomocí třídy CPkg… drží své unikátní jméno (string) a seznam závislostí
// (libovolný kontejner stringů, např. set). Požaduje se implementace metody void addDep(string depName),
// která přidá jméno balíčku do závislostí. Pokud dostaneme již obsažený balíček, metoda nic neudělá.
// Do třídy můžeme přidat libovolné vlastní pomocné metody.
//
// Třída CPkgSys pak eviduje všechny balíčky, a to v možných stavech 'dostupný' a 'nainstalovaný'. Metoda
// void addPkg(CPkg input) přidá balíček do dostupných (tedy balíček se ještě nenainstaluje). Metoda
// set<string> install(list<string> input) nainstaluje balíčky ve vstupním listu a všechny jejich závislosti
// (pokud ještě nejsou nainstalované). Je potřeba rozpoznat nainstalované balíčky (nic se nestane), balíčky
// dostupné k nainstalování (přidají se do výstupního setu a nainstalují se) a balíčky které vůbec nejsou
// evidované (metoda nic nenainstaluje a vyhodí vyjímku). V této metodě je potřeba vhodně prohledávat dostupné
// balíčky pomocí BFS. Třída také musí umožňovat výpis všech nainstalovaných balíčků pomocí operator «, balíčky
// jsou seřazené lexikograficky (ideálně ukládat v nějakém setu/mapě, jsou rovnou seřazené).

#include<iostream>
#include<cassert>
#include<vector>
#include<set>
#include<map>
#include<string>
#include<unordered_map>
#include<memory>
#include<unordered_set>
#include<queue>
#include<list>
#include<sstream>
#include<cstring>

using namespace std;

class CPkg{
  public:
    CPkg(string depName); //TODO
    CPkg &addDep (string depName); //TODO
    string m_depName;
    set<string> m_pkgDep; // package dependencies
  private:
};

CPkg::CPkg(string depName) : m_depName(depName) {}

CPkg &CPkg::addDep(string depName)
{
  m_pkgDep.insert(depName);
  return *this;
}

class CPkgSys{
  public:
    CPkgSys &addPkg(const CPkg &input); //TODO
    set<string> install(list<string> input); //TODO
    friend ostream &operator<<(ostream &os,const CPkgSys &pkg); //TODO
  private:
    map<string,set<string>> m_dependencies;
    set<string> m_available;
    set<string> m_installed;
};

CPkgSys &CPkgSys::addPkg(const CPkg &input)
{
  m_available.insert(input.m_depName);
  m_dependencies[input.m_depName] = input.m_pkgDep;
  return *this;
}

set<string> CPkgSys::install(list<string> input)
{
  queue<string> levels;
  set<string> tmpInstall, visited;
  string curr;

  for (auto &strIt : input)
  {
    if (m_available.find(strIt) == m_available.end())
      throw invalid_argument("Package not found.");

    curr = strIt;
    levels.push(curr);
    if (m_installed.find(curr) == m_installed.end())
      tmpInstall.insert(curr);

    while (!levels.empty())
    {
      curr = levels.front();
      levels.pop();

      for (auto &itemIt: m_dependencies.at(curr))
      {
        if (m_available.find(itemIt) == m_available.end())
          throw invalid_argument("Package not found.");

        if (visited.find(itemIt) == visited.end())
        {
          levels.push(itemIt);
          visited.insert(itemIt);
          if (m_installed.find(itemIt) == m_installed.end())
            tmpInstall.insert(itemIt);
        }
      }
    }
  }

  for (auto &item : tmpInstall)
    m_installed.insert(item);

  return tmpInstall;
}

ostream &operator<<(ostream &os, const CPkgSys &pkg)
{
  bool isFirst = true;
  for (auto &it : pkg.m_installed)
  {
    if (isFirst)
    {
      os << it;
      isFirst = false;
    }
    else
    {
      os << ", " << it;
    }
  }
  return os;
}

ostream &operator<<(ostream &os,const set<string> &s)
{
  cout << "T: ";
  for (auto &it : s)
  {
    cout << it << " ";
  }
  cout << endl;
  return os;
}

int main( ){
  CPkgSys s;
  stringstream ss;
  s.addPkg(CPkg("ssh").addDep("sudo").addDep("apt"))
   .addPkg(CPkg("sudo").addDep("git").addDep("c++"));
  s.addPkg(CPkg("apt"))
   .addPkg(CPkg("c++").addDep("c").addDep("asm").addDep("fortran"));
  s.addPkg(CPkg("git"))
   .addPkg(CPkg("c").addDep("kekw"))
   .addPkg(CPkg("kekw"))
   .addPkg(CPkg("asm"))
   .addPkg(CPkg("fortran"));
  s.addPkg(CPkg("python").addDep("bash").addDep("sadge"))
   .addPkg(CPkg("karel").addDep("python"))
   .addPkg(CPkg("bash").addDep("sadge"))
   .addPkg(CPkg("sadge"))
   .addPkg(CPkg("cython").addDep("dev"));
  s.addPkg(CPkg("perl"));

  ss << s;
  assert(ss.str() == "");
  ss.clear();
  ss.str("");

  set<string> t1 = s.install(list<string> {"sudo"});
  assert(t1 == (set<string> {"asm", "c", "c++", "fortran", "git", "kekw", "sudo"}));
  set<string> t2 = s.install(list<string> {"ssh", "c++"});
  assert(t2 == (set<string> {"apt", "ssh"}));

  ss << s;
  assert(ss.str() == "apt, asm, c, c++, fortran, git, kekw, ssh, sudo");
  ss.clear();
  ss.str("");

  try{
    set<string> e = s.install(list<string> {"karel", "cython"});
    assert("Sem ses nemel dostat debilku" == nullptr);
  }
  catch(const invalid_argument & e){
    assert(strcmp("Package not found.", e.what()) == 0);
  }

  set<string> t3 = s.install(list<string> {"karel", "fortran", "git"});
  assert(t3 == (set<string> {"bash", "karel", "python", "sadge"}));

  s.addPkg(CPkg("java").addDep("utils"))
   .addPkg(CPkg("utils").addDep("VB"))
   .addPkg(CPkg("VB").addDep("java"));

  set<string> t4 = s.install(list<string> {"java", "perl"});
  assert(t4 == (set<string> {"VB", "java", "perl", "utils"}));

  ss << s;
  assert(ss.str() == "VB, apt, asm, bash, c, c++, fortran, git, java, karel, kekw, perl, python, sadge, ssh, sudo, utils");
  ss.clear();
  ss.str("");

  CPkgSys k;
  k.addPkg(CPkg("ssh").addDep("sudo").addDep("apt"))
          .addPkg(CPkg("sudo").addDep("git"));
  k.addPkg(CPkg("apt"));
  k.addPkg(CPkg("git"))
          .addPkg(CPkg("c").addDep("kekw"))
          .addPkg(CPkg("kekw"))
          .addPkg(CPkg("asm"))
          .addPkg(CPkg("fortran"));
  k.addPkg(CPkg("python").addDep("bash").addDep("sadge"))
          .addPkg(CPkg("karel").addDep("python"))
          .addPkg(CPkg("bash").addDep("sadge"))
          .addPkg(CPkg("sadge"));
  k.addPkg(CPkg("perl").addDep("no"));

  set<string> t5 = k.install(list<string> {"asm"});
  assert(t5 == (set<string> {"asm"}));
  set<string> t6 = k.install(list<string> {"python", "ssh"});
  assert(t6 == (set<string> {"apt", "bash", "git", "python", "sadge", "ssh", "sudo"}));

  try{
    set<string> t7 = k.install(list<string> {"perl", "c"});
    assert("Sem ses nemel dostat debilku" == nullptr);
  }
  catch(const invalid_argument & e){
    assert(strcmp("Package not found.", e.what()) == 0);
  }
  set<string> t8 = k.install(list<string> {"c", "ssh", "karel"});

  assert(t8 == (set<string> {"c", "karel", "kekw"}));

  ss << k;
  assert(ss.str() == "apt, asm, bash, c, git, karel, kekw, python, sadge, ssh, sudo");
  ss.clear();
  ss.str("");
}