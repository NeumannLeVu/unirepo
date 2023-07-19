#ifndef __PROGTEST__
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <cmath>
#include <cassert>
#include <iostream> 
#include <iomanip> 
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include <memory>
using namespace std;
#endif /* __PROGTEST__ */

class CVATRegister {
  public:
    CVATRegister ( void ) = default;
    
    ~CVATRegister ( void ) {
      for ( size_t i = 0 ; i < m_ptrComp.size() ; ++i )
        delete m_ptrComp[i];
    }

    // add a new company - duplicit (if both name and address or id are same)
    // linear solution accepted
    bool newCompany ( const string & name, const string & addr, const string & taxID ) {
      Company * tmp = new Company ( name, addr, taxID );

      auto found = std::lower_bound ( m_ptrComp.begin(), m_ptrComp.end(), tmp, myCmp );
      if ( found != m_ptrComp.end() && **found == *tmp ) {
        delete tmp; return false;
      }
      
      auto foundId = std::lower_bound ( m_ptrId.begin(), m_ptrId.end(), tmp, myIdCmp );
      if ( foundId != m_ptrId.end() && **foundId == *tmp ) {
        delete tmp; return false;
      }

      m_ptrId.emplace ( foundId, tmp );
      m_ptrComp.emplace ( found, tmp );

      return true;
    }
  
    // remove company either by name and address or id
    // linear solution accepted
    bool cancelCompany ( const string & name, const string & addr ) {
      Company * tmp = new Company ( name, addr, "" );

      auto found = std::lower_bound ( m_ptrComp.begin(), m_ptrComp.end(), tmp, myCmp );
      auto position = found - m_ptrComp.begin();

      if ( found != m_ptrComp.end() && **found == *tmp ) {
        auto foundId = std::lower_bound ( m_ptrId.begin(), m_ptrId.end(), *found, myIdCmp );
        
        delete m_ptrComp[position];

        m_ptrComp.erase ( found );
        m_ptrId.erase ( foundId );
        delete tmp; return true;
      }
      delete tmp; return false;
    }
    
    bool cancelCompany ( const string & taxID ) {
      Company * tmp = new Company ( "", "", taxID );

      auto foundId = std::lower_bound ( m_ptrId.begin(), m_ptrId.end(), tmp, myIdCmp );
      auto position = foundId - m_ptrId.begin();

      if ( foundId != m_ptrId.end() && **foundId == *tmp ) {
        auto found = std::lower_bound ( m_ptrComp.begin(), m_ptrComp.end(), *foundId, myCmp );

        delete m_ptrId[position];

        m_ptrId.erase ( foundId );
        m_ptrComp.erase ( found );
        delete tmp; return true;
      }
      delete tmp; return false;
    }

    // get income company
    // better than linear
    bool invoice ( const string & taxID, unsigned int amount ) {
      Company * tmp = new Company ( "", "", taxID );

      auto foundId = std::lower_bound ( m_ptrId.begin(), m_ptrId.end(), tmp, myIdCmp );

      if ( foundId != m_ptrId.end() && **foundId == *tmp ) {
        (*foundId)->m_sum = (*foundId)->m_sum + amount;
        m_invoices.push_back ( amount );
        delete tmp; return true;
      }

      delete tmp; return false;
    }
    
    bool invoice ( const string & name, const string & addr, unsigned int amount ) {
      Company * tmp = new Company ( name, addr, "" );

      auto found = std::lower_bound ( m_ptrComp.begin(), m_ptrComp.end(), tmp, myCmp );

      if ( found != m_ptrComp.end() && **found == *tmp ) {
        (*found)->m_sum = (*found)->m_sum + amount;
        m_invoices.push_back ( amount );
        delete tmp; return true;
      }
      delete tmp; return false;
    }

    // get sum of income of the company
    // better than linear
    bool audit ( const string & name, const string & addr, unsigned int & sumIncome ) const {
      Company * tmp = new Company ( name, addr, "" );

      auto found = std::lower_bound ( m_ptrComp.begin(), m_ptrComp.end(), tmp, myCmp );

      if ( found != m_ptrComp.end() && **found == *tmp ) {
        sumIncome = (*found)->m_sum;
        delete tmp; return true;
      }
      delete tmp; return false;
    }
    
    bool audit ( const string & taxID, unsigned int & sumIncome ) const {
      Company * tmp = new Company ( "", "", taxID );

      auto foundId = std::lower_bound ( m_ptrId.begin(), m_ptrId.end(), tmp, myIdCmp );

      if ( foundId != m_ptrId.end() && **foundId == *tmp ) {
        sumIncome = (*foundId)->m_sum;
        delete tmp; return true;
      }

      delete tmp; return false;
    }

    // get the first company
    bool firstCompany ( string & name, string & addr ) const {
      if ( m_ptrComp.empty() ) return false;
      name = m_ptrComp[0]->m_name;
      addr = m_ptrComp[0]->m_addr;
      return true;
    }

    // next to the chosen one
    bool nextCompany ( string & name, string & addr ) const {
      if ( m_ptrComp.empty() ) return false;

      Company * tmp = new Company ( name, addr, "" );
      auto found = std::upper_bound ( m_ptrComp.begin(), m_ptrComp.end(), tmp, myCmp );

      if ( found != m_ptrComp.end() ) {
        name = (*found)->m_name;
        addr = (*found)->m_addr;
        delete tmp; return true;
      }
      delete tmp; return false;
    }

    // get median from all invoices, if even amount, take the higher one
    unsigned int  medianInvoice  ( void ) const {
      if ( m_invoices.empty() ) return 0;

      std::sort ( m_invoices.begin(), m_invoices.end() );
      size_t position = m_invoices.size() / 2;
      
      return m_invoices[position];
    }

    void printComp (  ) {
      for ( size_t i = 0 ; i < m_ptrComp.size() ; ++i )
        std::cout << "(" << m_ptrComp[i]->m_name << ", " << m_ptrComp[i]->m_addr << ", " << m_ptrComp[i]->m_sum << ")" << std::endl;
    }
  private:
    struct Company {
      string m_name;
      string m_addr;
      string m_lcName;
      string m_lcAddr;
      string m_id;
      unsigned m_sum;

      Company ( const string & name, const string & addr, const string & taxID ) 
      :m_name (name),
       m_addr (addr),
       m_id (taxID),
       m_sum (0) { 
        // use to lower case each characters in a string from 
        // https://thispointer.com/converting-a-string-to-upper-lower-case-in-c-using-stl-boost-library/#:~:text=Convert%20a%20String%20to%20Lower%20Case%20using%20STL&text=int%20tolower%20(%20int%20c%20)%3B,function%20each%20of%20them%20i.e.
        m_lcName = name;
        m_lcAddr = addr;
        std::for_each ( m_lcName.begin(), m_lcName.end(), [] ( char & c ) {
          c = ::tolower (c);
        } ); 
        std::for_each ( m_lcAddr.begin(), m_lcAddr.end(), [] ( char & c ) {
          c = ::tolower (c);
        } );
      }

      bool operator == ( const Company & b ) const {
        return ( m_lcName == b.m_lcName && m_lcAddr == b.m_lcAddr ) || ( m_id == b.m_id );
      }

    };
    vector <Company*> m_ptrComp;
    vector <Company*> m_ptrId;
    mutable vector <unsigned> m_invoices;
     
    static bool myCmp ( Company const * c, Company const * tmp ) {
      if ( c->m_lcName == tmp->m_lcName )
        return c->m_lcAddr < tmp->m_lcAddr;
      else 
        return c->m_lcName < tmp->m_lcName;
    }
    static bool myIdCmp ( Company const * c, Company const * tmp ) {
      return c->m_id < tmp->m_id;
    }
};

#ifndef __PROGTEST__
int main ( void ) {
  string name, addr;
  unsigned int sumIncome;
  
  CVATRegister b1;
  assert ( b1 . newCompany ( "ACME", "Thakurova", "666/666" ) );
  assert ( b1 . newCompany ( "ACME", "Kolejni", "666/666/666" ) );
  assert ( b1 . newCompany ( "Dummy", "Thakurova", "123456" ) );

  assert ( ! b1 . cancelCompany ( "", "" ) );
  assert ( ! b1 . cancelCompany ( "", "wf" ) );
  assert ( ! b1 . cancelCompany ( "" ) );
  assert ( b1 . newCompany ( "", "", "" ) );
  assert ( ! b1 . newCompany ( "a", "b", "" ) );
  assert ( ! b1 . newCompany ( "", "", "wef" ) );

  assert ( ! b1 . invoice ( "111111111", 3000 ) );

  assert ( b1 . newCompany ( "ACME", "Kolefwefjni", "666/6dfvf66/666" ) );
  assert ( ! b1 . newCompany ( "Dummy", "Thakurova", "123456" ) );
  assert ( ! b1 . newCompany ( "ACME", "Thakurova", "666/666" ) );
  assert ( b1 . newCompany ( "ewACME", "zzgrhakurova", "666/69766" ) );
  assert ( b1 . newCompany ( "ewACME", "zzT", "66/666" ) );
  assert ( b1 . newCompany ( "ewACME", "zzThrova", "66666" ) );
  assert ( b1 . newCompany ( "ewACME", "sasAThakova", "666/" ) );
  assert ( b1 . newCompany ( "weACME", "zzrewe", "643566/666" ) );
  assert ( b1 . newCompany ( "weACME", "zzzezzzrf", "6345" ) );
  assert ( b1 . newCompany ( "weACME", "zzThakur", "6345666" ) );
  assert ( b1 . newCompany ( "weACME", "zThakuro34534va", "666/6345566" ) );
  assert ( b1 . newCompany ( "weACME", "zzzzzzThakuro3453va", "663456/666" ) );
  assert ( b1 . newCompany ( "weACME", "zzzTwrega", "63453666" ) );
  assert ( b1 . newCompany ( "weACME", "zzzzzzThawgegrova", "66wr/666" ) );
  assert ( b1 . newCompany ( "weACME", "xxxThakurwreova", "666/we66" ) );
  assert ( b1 . newCompany ( "wAcne", "xThakurwqeeova", "666/wer66" ) );
  assert ( b1 . newCompany ( "wAcne", "xxxxThakurovcva", "666/wre66" ) );
  assert ( b1 . newCompany ( "wAcne", "xxThakuroxcvbva", "dfs6" ) );
  assert ( b1 . newCompany ( "wAcne", "yyThakusfdsrova", "66dsf6/666" ) );
  assert ( b1 . newCompany ( "wAcne", "yThakursdfova", "666/66dfsd6" ) );
  assert ( b1 . newCompany ( "wAcne", "yyyThakudsfsrova", "666/6sdf66" ) );
  assert ( b1 . newCompany ( "wAcne", "yzThakursdfsova", "666/6sdfs66" ) );
  assert ( b1 . newCompany ( "wAcne", "xyzThakurfsdsdova", "666/6sfds66" ) );
  assert ( b1 . newCompany ( "wAcne", "zfsThakurfsdsdova", "666/66sdfs6" ) );
  assert ( b1 . newCompany ( "wAcne", "Tzdrhakursfsdfova", "sdfsfd666/666" ) );
  assert ( b1 . newCompany ( "wAcne", "zxThakursdfova", "666/sdfs666" ) );
  assert ( b1 . newCompany ( "wAcne", "xzThakursdfova", "666/66sffssd6" ) );
  assert ( b1 . newCompany ( "wAcne", "zxzxThakurosdfgva", "666/6ss6ssdf6" ) );
  assert ( b1 . newCompany ( "wAcne", "zxzzThakurosgsva", "66sfd6/sdfsd666" ) );
  assert ( b1 . newCompany ( "wAcne", "zxzThakurdfsgdsfova", "666sdfsdf/666" ) );
  assert ( b1 . newCompany ( "wAcne", "xxzxzxThakudsfgdsfrova", "6sdf66/6sdff66" ) );
  assert ( b1 . newCompany ( "wAcne", "ztrtThakurdsgdfova", "666/6dsfsd66" ) );
  assert ( b1 . newCompany ( "wAcne", "zrgThasdfgdfgkurova", "666/66dfgsd6" ) );
  assert ( b1 . newCompany ( "wAcne", "zccThakurovsdfga", "6dfgs66/666" ) );
  assert ( b1 . newCompany ( "wAcne", "zfreThakurosdfga", "6/666" ) );


  assert ( b1 . invoice ( "666/666", 2000 ) );
  assert ( b1 . medianInvoice () == 2000 );
  assert ( b1 . invoice ( "666/666/666", 3000 ) );
  assert ( b1 . medianInvoice () == 3000 );
  assert ( b1 . invoice ( "123456", 4000 ) );
  assert ( b1 . medianInvoice () == 3000 );
  assert ( b1 . invoice ( "aCmE", "Kolejni", 5000 ) );
  assert ( b1 . medianInvoice () == 4000 );
  assert ( b1 . audit ( "ACME", "Kolejni", sumIncome ) && sumIncome == 8000 );
  assert ( b1 . audit ( "123456", sumIncome ) && sumIncome == 4000 );
  // assert ( b1 . firstCompany ( name, addr ) && name == "ACME" && addr == "Kolejni" );
  // assert ( b1 . nextCompany ( name, addr ) && name == "ACME" && addr == "Thakurova" );
  // assert ( b1 . nextCompany ( name, addr ) && name == "Dummy" && addr == "Thakurova" );
  // assert ( ! b1 . nextCompany ( name, addr ) );
  assert ( b1 . cancelCompany ( "ACME", "KoLeJnI" ) );
  assert ( b1 . medianInvoice () == 4000 );
  assert ( b1 . cancelCompany ( "666/666" ) );
  assert ( b1 . medianInvoice () == 4000 );
  assert ( b1 . invoice ( "123456", 100 ) );
  assert ( b1 . medianInvoice () == 3000 );
  assert ( b1 . invoice ( "123456", 300 ) );
  assert ( b1 . medianInvoice () == 3000 );
  assert ( b1 . invoice ( "123456", 200 ) );
  assert ( b1 . medianInvoice () == 2000 );
  assert ( b1 . invoice ( "123456", 230 ) );
  assert ( b1 . medianInvoice () == 2000 );
  assert ( b1 . invoice ( "123456", 830 ) );
  assert ( b1 . medianInvoice () == 830 );
  assert ( b1 . invoice ( "123456", 1830 ) );
  assert ( b1 . medianInvoice () == 1830 );
  assert ( b1 . invoice ( "123456", 2830 ) );
  assert ( b1 . medianInvoice () == 1830 );
  assert ( b1 . invoice ( "123456", 2830 ) );
  assert ( b1 . medianInvoice () == 2000 );
  assert ( b1 . invoice ( "123456", 3200 ) );
  assert ( b1 . medianInvoice () == 2000 );
  // assert ( b1 . firstCompany ( name, addr ) && name == "Dummy" && addr == "Thakurova" );
  // assert ( ! b1 . nextCompany ( name, addr ) );
  assert ( b1 . cancelCompany ( "123456" ) );
  // assert ( ! b1 . firstCompany ( name, addr ) );
  // assert ( b1 . cancelCompany ( "666/6dfvf66/666" ) );   


  CVATRegister b2;
  assert ( b2 . newCompany ( "ACME", "Kolejni", "abcdef" ) );
  assert ( b2 . newCompany ( "Dummy", "Kolejni", "123456" ) );
  assert ( ! b2 . newCompany ( "AcMe", "kOlEjNi", "1234" ) );
  assert ( b2 . newCompany ( "Dummy", "Thakurova", "ABCDEF" ) );
  assert ( b2 . medianInvoice () == 0 );
  assert ( b2 . invoice ( "ABCDEF", 1000 ) );
  assert ( b2 . medianInvoice () == 1000 );
  assert ( b2 . invoice ( "abcdef", 2000 ) );
  assert ( b2 . medianInvoice () == 2000 );
  assert ( b2 . invoice ( "aCMe", "kOlEjNi", 3000 ) );
  assert ( b2 . medianInvoice () == 2000 );
  assert ( ! b2 . invoice ( "1234567", 100 ) );
  assert ( ! b2 . invoice ( "ACE", "Kolejni", 100 ) );
  assert ( ! b2 . invoice ( "ACME", "Thakurova", 100 ) );
  assert ( ! b2 . audit ( "1234567", sumIncome ) );
  assert ( ! b2 . audit ( "ACE", "Kolejni", sumIncome ) );
  assert ( ! b2 . audit ( "ACME", "Thakurova", sumIncome ) );
  assert ( ! b2 . cancelCompany ( "1234567" ) );
  assert ( ! b2 . cancelCompany ( "ACE", "Kolejni" ) );
  assert ( ! b2 . cancelCompany ( "ACME", "Thakurova" ) );
  assert ( b2 . cancelCompany ( "abcdef" ) );
  assert ( b2 . medianInvoice () == 2000 );
  assert ( ! b2 . cancelCompany ( "abcdef" ) );
  assert ( b2 . newCompany ( "ACME", "Kolejni", "abcdef" ) );
  assert ( b2 . cancelCompany ( "ACME", "Kolejni" ) );
  assert ( ! b2 . cancelCompany ( "ACME", "Kolejni" ) );

  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */