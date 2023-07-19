#ifndef __PROGTEST__
#include <cstring>
#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <cctype>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <stdexcept>
#include <algorithm>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <memory>
using namespace std;
#endif /* __PROGTEST__ */

class CParentType
{
protected:
  std::string m_type;
  size_t m_size;

public:
  CParentType() = default;

  CParentType(std::string s, size_t i)
      : m_type(s), m_size(i){};

  virtual std::shared_ptr<CParentType> clone() const = 0;

  virtual ~CParentType() = default;

  virtual size_t getSize() const = 0;

  virtual bool operator==(const CParentType &other) const = 0;

  bool operator!=(const CParentType &other) const
  {
    return !(*this == other);
  };
  virtual void print(ostream &os) const = 0;
};

ostream &operator<<(ostream &os, const CParentType &o);

class CDataTypeInt : public CParentType
{
public:
  CDataTypeInt() : CParentType("int"s, 4){};
  ~CDataTypeInt() override = default;

  std::shared_ptr<CParentType> clone() const override
  {
    return std::shared_ptr<CParentType>{new CDataTypeInt(*this)};
  }

  size_t getSize() const override
  {
    return m_size;
  }

  bool operator==(const CParentType &other) const override
  {
    const CDataTypeInt *sameType = dynamic_cast<const CDataTypeInt *>(&other);
    return sameType == nullptr ? false : true;
  }

  void print(ostream &os) const override
  {
    os << m_type;
  }
};

class CDataTypeDouble : public CParentType
{
public:
  CDataTypeDouble() : CParentType("double"s, 8){};
  ~CDataTypeDouble() override = default;

  std::shared_ptr<CParentType> clone() const override
  {
    return std::shared_ptr<CParentType>{new CDataTypeDouble(*this)};
  }

  size_t getSize() const override
  {
    return m_size;
  }

  bool operator==(const CParentType &other) const override
  {
    const CDataTypeDouble *sameType = dynamic_cast<const CDataTypeDouble *>(&other);
    return sameType == nullptr ? false : true;
  }

  void print(ostream &os) const override
  {
    os << m_type;
  }
};

class CDataTypeEnum : public CParentType
{
private:
  std::vector<std::string> m_data;

public:
  CDataTypeEnum() : CParentType("enum"s, 4){};
  ~CDataTypeEnum() override{};

  std::shared_ptr<CParentType> clone() const override
  {
    return std::shared_ptr<CParentType>{new CDataTypeEnum(*this)};
  }

  size_t getSize() const override
  {
    return m_size;
  }

  CDataTypeEnum &add(std::string value)
  {
    for (const auto &i : m_data)
    {
      if (value == i)
      {
        throw invalid_argument("Duplicate enum value: " + value);
      }
    }
    m_data.push_back(value);
    return (*this);
  }

  virtual bool operator==(const CParentType &other) const override
  {
    const CDataTypeEnum *sameType = dynamic_cast<const CDataTypeEnum *>(&other);

    if (sameType == nullptr)
      return false;

    if (m_data.size() != sameType->m_data.size())
      return false;

    for (size_t i = 0; i < m_data.size(); ++i)
    {
      if (m_data[i] != sameType->m_data[i])
        return false;
    }
    return true;
  }

  void print(ostream &os) const override
  {
    os << m_type << std::endl;
    os << "{" << std::endl;
    for (size_t i = 0; i < m_data.size(); ++i)
    {
      if (i >= m_data.size() - 1)
        os << " " << m_data[i] << std::endl;
      else
        os << " " << m_data[i] << ", " << std::endl;
    }
    os << "}" << std::endl;
  }
};

class CDataTypeStruct : public CParentType
{
private:
  std::vector<pair<std::string, std::shared_ptr<CParentType>>> m_data;

public:
  CDataTypeStruct() : CParentType("struct"s, 0){};
  ~CDataTypeStruct() override{};

  std::shared_ptr<CParentType> clone() const override
  {
    return std::shared_ptr<CParentType>{new CDataTypeStruct(*this)};
  }

  size_t getSize() const override
  {
    return m_size;
  }

  CDataTypeStruct &addField(const std::string &name, const CParentType &type)
  {
    for (const auto &i : m_data)
    {
      if (name == i.first)
      {
        throw invalid_argument("Duplicate field: " + name);
      }
    }

    m_data.emplace_back(name, type.clone());
    m_size += type.getSize();
    return (*this);
  }

  CParentType &field(const std::string &name) const
  {
    for (const auto &[m_name, m_type] : m_data)
    {
      if (m_name == name)
      {
        return (*m_type);
      }
    }
    throw invalid_argument("Unknown field: " + name);
  }

  bool operator==(const CParentType &other) const override
  {
    const CDataTypeStruct *sameType = dynamic_cast<const CDataTypeStruct *>(&other);

    if (sameType == nullptr || m_size != other.getSize())
      return false;

    for (size_t i = 0; i < m_data.size(); ++i)
    {
      if (*(m_data[i].second) != *(sameType->m_data[i].second))
      {
        return false;
      }
    }
    return true;
  }

  void print(ostream &os) const override
  {
    os << m_type << std::endl;
    os << "{" << std::endl;
    for (size_t i = 0; i < m_data.size(); ++i)
    {
      os << " " << *(m_data[i].second) << " " << m_data[i].first << ";" << std::endl;
    }
    os << "}" << std::endl;
  }
};

ostream &operator<<(ostream &os, const CParentType &o)
{
  o.print(os);
  return os;
}

#ifndef __PROGTEST__

// /dev/null magic :-)
string duha_jeeee(const string &str, size_t pos)
{
  return str.substr(0, pos) + "\033[31m" + str.substr(pos) + "\033[0m";
}

static bool whitespaceMatch(const string &a,
                            const string &b)
{
  size_t i = 0, j = 0;
  for (i = 0, j = 0; i < a.length() && j < b.length();)
  {
    if (isspace(a[i]))
    {
      i++;
      continue;
    }
    if (isspace(b[j]))
    {
      j++;
      continue;
    }
    if (a[i++] != b[j++])
    {
      std::cout << "You:  " << duha_jeeee(a, i) << "\nCORRECT:  " << duha_jeeee(b, j) << std::endl;
      return false;
    }
  }
  while (isspace(b[j]) && j < b.length())
    j++;
  while (isspace(a[i]) && i < a.length())
    i++;
  if (i != a.length() || j != b.length())
  {
    std::cout << "You:  " << duha_jeeee(a, i) << "\nCORRECT:  " << duha_jeeee(b, j) << std::endl;
    return false;
  }
  return true;
}

template <typename T_>
static bool whitespaceMatch(const T_ &x, const string &ref)
{
  ostringstream oss;
  oss << x;
  return whitespaceMatch(oss.str(), ref);
}
// /dev/null magic :-)

int main(void)
{
  CDataTypeStruct a = CDataTypeStruct().addField("m_Length", CDataTypeInt()).addField("m_Status", CDataTypeEnum().add("NEW").add("FIXED").add("BROKEN").add("DEAD")).addField("m_Ratio", CDataTypeDouble());

  CDataTypeStruct b = CDataTypeStruct().addField("m_Length", CDataTypeInt()).addField("m_Status", CDataTypeEnum().add("NEW").add("FIXED").add("BROKEN").add("READY")).addField("m_Ratio", CDataTypeDouble());

  CDataTypeStruct c = CDataTypeStruct().addField("m_First", CDataTypeInt()).addField("m_Second", CDataTypeEnum().add("NEW").add("FIXED").add("BROKEN").add("DEAD")).addField("m_Third", CDataTypeDouble());

  CDataTypeStruct d = CDataTypeStruct().addField("m_Length", CDataTypeInt()).addField("m_Status", CDataTypeEnum().add("NEW").add("FIXED").add("BROKEN").add("DEAD")).addField("m_Ratio", CDataTypeInt());
  assert(whitespaceMatch(a, "struct\n"
                            "{\n"
                            "  int m_Length;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    DEAD\n"
                            "  } m_Status;\n"
                            "  double m_Ratio;\n"
                            "}"));

  assert(whitespaceMatch(b, "struct\n"
                            "{\n"
                            "  int m_Length;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    READY\n"
                            "  } m_Status;\n"
                            "  double m_Ratio;\n"
                            "}"));

  assert(whitespaceMatch(c, "struct\n"
                            "{\n"
                            "  int m_First;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    DEAD\n"
                            "  } m_Second;\n"
                            "  double m_Third;\n"
                            "}"));

  assert(whitespaceMatch(d, "struct\n"
                            "{\n"
                            "  int m_Length;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    DEAD\n"
                            "  } m_Status;\n"
                            "  int m_Ratio;\n"
                            "}"));

  assert(a != b);
  assert(a == c);
  assert(a != d);
  assert(a.field("m_Status") == CDataTypeEnum().add("NEW").add("FIXED").add("BROKEN").add("DEAD"));
  assert(a.field("m_Status") != CDataTypeEnum().add("NEW").add("BROKEN").add("FIXED").add("DEAD"));
  assert(a != CDataTypeInt());
  assert(whitespaceMatch(a.field("m_Status"), "enum\n"
                                              "{\n"
                                              "  NEW,\n"
                                              "  FIXED,\n"
                                              "  BROKEN,\n"
                                              "  DEAD\n"
                                              "}"));

  CDataTypeStruct aOld = a;
  b.addField("m_Other", CDataTypeDouble());

  a.addField("m_Sum", CDataTypeInt());

  assert(a != aOld);
  assert(a != c);
  assert(aOld == c);
  assert(whitespaceMatch(a, "struct\n"
                            "{\n"
                            "  int m_Length;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    DEAD\n"
                            "  } m_Status;\n"
                            "  double m_Ratio;\n"
                            "  int m_Sum;\n"
                            "}"));

  assert(whitespaceMatch(b, "struct\n"
                            "{\n"
                            "  int m_Length;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    READY\n"
                            "  } m_Status;\n"
                            "  double m_Ratio;\n"
                            "  double m_Other;\n"
                            "}"));

  c.addField("m_Another", a.field("m_Status"));

  assert(whitespaceMatch(c, "struct\n"
                            "{\n"
                            "  int m_First;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    DEAD\n"
                            "  } m_Second;\n"
                            "  double m_Third;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    DEAD\n"
                            "  } m_Another;\n"
                            "}"));

  d.addField("m_Another", a.field("m_Ratio"));

  assert(whitespaceMatch(d, "struct\n"
                            "{\n"
                            "  int m_Length;\n"
                            "  enum\n"
                            "  {\n"
                            "    NEW,\n"
                            "    FIXED,\n"
                            "    BROKEN,\n"
                            "    DEAD\n"
                            "  } m_Status;\n"
                            "  int m_Ratio;\n"
                            "  double m_Another;\n"
                            "}"));

  assert(a.getSize() == 20);
  assert(b.getSize() == 24);
  try
  {
    a.addField("m_Status", CDataTypeInt());
    assert("addField: missing exception!" == nullptr);
  }
  catch (const invalid_argument &e)
  {
    assert(e.what() == "Duplicate field: m_Status"sv);
  }

  try
  {
    cout << a.field("m_Fail") << endl;
    assert("field: missing exception!" == nullptr);
  }
  catch (const invalid_argument &e)
  {
    assert(e.what() == "Unknown field: m_Fail"sv);
  }

  try
  {
    CDataTypeEnum en;
    en.add("FIRST").add("SECOND").add("FIRST");
    assert("add: missing exception!" == nullptr);
  }
  catch (const invalid_argument &e)
  {
    assert(e.what() == "Duplicate enum value: FIRST"sv);
  }

  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
