#ifndef __PROGTEST__
#include <cassert>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <iostream>
using namespace std;
#endif /* __PROGTEST__ */

struct TVersions {
  uint32_t m_pos;
  uint32_t m_size;
  uint32_t m_cap;
  uint8_t * m_data;

  TVersions ( ) 
  : m_pos(0),
    m_size(0), 
    m_cap(0) { 
    m_data = new uint8_t[m_cap];
  }

  TVersions ( TVersions & x ) {
    if ( m_cap < x.m_cap ) {
      resize( x.m_cap );
    } 
    
    m_cap = x.m_cap;
    m_size = x.m_size;
    m_pos = x.m_pos;

    for ( uint32_t i = 0 ; i < x.m_size ; ++i ) {
      m_data[i] = x.m_data[i];
    }
    
  }

  ~TVersions ( ) {
    delete [] m_data;
  }

  TVersions & operator = ( TVersions & x ) {
    if ( this == &x ) return *this;

    if ( m_cap < x.m_cap ) {
      resize( x.m_cap );
    } 
    
    m_cap = x.m_cap;
    m_size = x.m_size;
    m_pos = x.m_pos;

    for ( uint32_t i = 0 ; i < x.m_size ; ++i ) {
      this->m_data[i] = x.m_data[i];
    }
    return *this;
  }

  void resize ( uint32_t x ) {
    m_cap = x;
    uint8_t * tmp = new uint8_t[m_cap];
    for ( uint32_t i = 0 ; i < m_size ; ++i ) {
      tmp[i] = m_data[i];
    }
    delete [] m_data;
    m_data = tmp;
  }

  void resize ( ) {
    m_cap = 10 + 2 * m_cap;
    uint8_t * tmp = new uint8_t[m_cap];
    for ( uint32_t i = 0 ; i < m_size ; ++i ) {
      tmp[i] = m_data[i];
    }
    delete [] m_data;
    m_data = tmp;
  }

  void push_back ( uint8_t a ) {
    if ( m_size >= m_cap ) {
      resize ( );
    }
    m_data[m_size++] = a;
  }

  void at ( uint32_t i, uint8_t x ) {
    if ( m_pos == m_cap ) {
      resize ( );
    }
    m_data[i] = x;
    m_pos++;
    if ( m_pos >= m_size ) {
      m_size = m_pos;
    }
  }

  void printArray ( ) {
    for ( uint32_t i = 0 ; i < m_size ; ++i ) {
      std::cout << i << ": " << (int) m_data[i] << std::endl;
    }
  }

};


class CFile {
  public:
    CFile ( void )
    : m_size(1),
      m_cap(10) {
        m_version = new TVersions[m_cap];
      }

    CFile ( const CFile & x ) {
      m_size = x.m_size;
      m_cap = x.m_cap;
      m_version = new TVersions [m_cap];
      for ( uint32_t i = 0 ; i < x.m_size ; ++i ) {
        m_version[i] = x.m_version[i];
      }
    }

    CFile & operator = ( const CFile & x ) {
      if ( this == &x ) return *this;

      delete [] m_version;

      m_size = x.m_size;
      m_cap = x.m_cap;
      m_version = new TVersions [m_cap];
      for ( uint32_t i = 0 ; i < x.m_size ; ++i ) {
        m_version[i] = x.m_version[i];
      }
      return *this;
    }
    // copy constructor, destructor, op=

    ~CFile ( void ) {
      delete [] m_version;
    }

    void resize() {
      m_cap = 10 + 2 * m_cap;
      TVersions * tmp = new TVersions[m_cap];
      for ( uint32_t i = 0 ; i < m_size ; ++i ) {
        tmp[i] = m_version[i];
      }
      delete [] m_version;
      m_version = tmp;
    }

    bool seek ( uint32_t offset ) {
      if ( offset > m_version[m_size-1].m_size ) {
        return false;
      }
      m_version[m_size-1].m_pos = offset;
      return true;
    }

    uint32_t read ( uint8_t * dst, uint32_t bytes ) {
      uint32_t cnt = 0;
      // m_version[m_size-1].printArray();
      // std::cout << "size " << m_size << std::endl;


      for ( uint32_t i = m_version[m_size-1].m_pos, j = 0 ; i < m_version[m_size-1].m_pos + bytes ; ++i, ++j ) {
        if ( i >= m_version[m_size-1].m_size ) break;
  
        dst[j] = m_version[m_size-1].m_data[i];
        // std::cout << "dst" << j << ": " << (int) dst [j] << ", src" << i << ": " << (int) m_version[m_size-1].m_data[i] << std::endl;
        ++cnt;
      }
      m_version[m_size-1].m_pos += cnt;

      return cnt;
    }

    uint32_t write ( const uint8_t * src, uint32_t bytes ) {
      uint32_t actual = m_version[m_size-1].m_pos;
      for ( uint32_t i = actual, j = 0 ; i < bytes + actual ; ++i, ++j ) {
        m_version[m_size-1].at( i, src[j] );
      }
      /*
      if ( m_version[m_size-1].m_pos >= m_version[m_size-1].m_size ) {
        m_version[m_size-1].m_size = m_version[m_size-1].m_pos;
      }*/
      return bytes;
    }

    void truncate ( void ) {
      m_version[m_size-1].m_size = m_version[m_size-1].m_pos;
    }

    uint32_t fileSize ( void ) const {
      return m_version[m_size-1].m_size;
    }

    void addVersion ( void ) {
      m_size++;
      if ( m_size >= m_cap ) {
        resize ( );
      }
      m_version[m_size-1] = m_version[m_size-2];
    }

    bool undoVersion ( void ) {
      if ( m_size-1 <= 0 ) return false;
      m_size--;
      return true;
    }
  private:
    uint32_t m_size;
    uint32_t m_cap;
    TVersions * m_version;
};

#ifndef __PROGTEST__
bool writeTest ( CFile & x, const initializer_list<uint8_t> & data, uint32_t wrLen ) {
  return x . write ( data . begin (), data . size () ) == wrLen;
}

bool readTest ( CFile & x, const initializer_list<uint8_t> & data, uint32_t rdLen ) {
  uint8_t  tmp[100];
  uint32_t idx = 0;

  if ( x . read ( tmp, rdLen ) != data . size ())
    return false;
  for ( auto v : data )
    if ( tmp[idx++] != v )
      return false;
  return true;
}

int main ( void ) {
  CFile f0;
  assert ( writeTest ( f0, { 10, 20, 30 }, 3 ) );
  assert ( f0 . fileSize () == 3 );
  assert ( writeTest ( f0, { 60, 70, 80 }, 3 ) );
//   assert ( writeTest ( f0, { 60, 70, 80 }, 3 ) );
//   assert ( writeTest ( f0, { 60, 70, 80 }, 3 ) );
//   assert ( writeTest ( f0, { 60, 70, 80 }, 3 ) );
//   assert ( writeTest ( f0, { 60, 70, 80 }, 3 ) );
  assert ( f0 . fileSize () == 6 );
  assert ( f0 . seek ( 2 ));
  assert ( writeTest ( f0, { 5, 4 }, 2 ) );
  assert ( f0 . fileSize () == 6 );
  assert ( f0 . seek ( 1 ));
  assert ( readTest ( f0, { 20, 5, 4, 70, 80 }, 7 ));
  assert ( f0 . seek ( 3 ));
  f0 . addVersion();
  assert ( f0 . seek ( 6 ));
  assert ( writeTest ( f0, { 100, 101, 102, 103 }, 4 ) );
  f0 . addVersion();
  assert ( f0 . seek ( 5 ));
  CFile f1 ( f0 );
  f0 . truncate ();
  assert ( f0 . seek ( 0 ));
  assert ( readTest ( f0, { 10, 20, 5, 4, 70 }, 20 ));
  assert ( f0 . undoVersion () );
  assert ( f0 . seek ( 0 ));
  assert ( readTest ( f0, { 10, 20, 5, 4, 70, 80, 100, 101, 102, 103 }, 20 ));
  assert ( f0 . undoVersion () );
  assert ( f0 . seek ( 0 ));
  assert ( readTest ( f0, { 10, 20, 5, 4, 70, 80 }, 20 ));
  assert ( !f0 . seek ( 100 ));
  assert ( writeTest ( f1, { 200, 210, 220 }, 3 ) );
  assert ( f1 . seek ( 0 ));
  assert ( readTest ( f1, { 10, 20, 5, 4, 70, 200, 210, 220, 102, 103 }, 20 ));
  assert ( f1 . undoVersion () );
  assert ( f1 . undoVersion () );
  assert ( readTest ( f1, { 4, 70, 80 }, 20 ));
  assert ( !f1 . undoVersion () );

  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
