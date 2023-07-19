#ifndef __PROGTEST__
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <climits>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>
#include <set>
#include <queue>
#include <memory>
#include <functional>
#include <stdexcept>
using namespace std;
#endif /* __PROGTEST__ */

using namespace std;

int global = 0; //debug 

class CIFile {
  private:
    char m_byte;
    bool m_buffer[8];
    int m_used = 8;
    const char * m_inF;
    bool m_success = true;
  public:
    ifstream is;
    CIFile ( const char * m_inF ) 
    : is ( m_inF , ios::in | ios::binary ) {
    }

    void closeFile ( ) {
      is.close ();
    }

    bool getByte ( ) {
      // global++;
      if ( ! is.get( m_byte ) )
        return false;
      for ( int i = 7 ; i >= 0 ; --i )
        m_buffer[7-i] = ((m_byte >> i) & 1);
      return true;
    }

    bool getBit (  ) {
      if ( m_used == 8 ) {
        if ( !getByte() )
          return { m_success = false };
        m_used = 0;
      }
      return m_buffer[m_used++];
    }

    bool getSuccess ( ) {
      return m_success;
    }

    void printByte ( ) const {
      cout << "\nByte ";
      for ( int i = 0 ; i < 8 ; ++i )
        cout << m_buffer[i];
      cout << endl;
    }
};

struct Tree {
  char m_data;
  Tree * m_left;
  Tree * m_right;

  Tree ( char initVal ) 
  : m_data (-1), 
    m_left (nullptr),
    m_right (nullptr) {
    }
  
  static Tree * makeNode ( char m_data ) {
    Tree * m_node = new Tree (m_data);
    return m_node;
  }
};

class COFile { 
  private:
    const char * m_outF;
  public:
    ofstream os;
    COFile ( const char * m_outF ) 
    : os ( m_outF ) {       
    }

    bool writeData ( char * data ) {
      return os.write ( data, 1 ) ? true : false; // !! os.write ( data, 1 );
    }

    void closeFile ( ) {
      os.close();
    }
};

char getTreeChar ( CIFile & file ) {
  char data = 0;
  for ( int i = 7 ; i >= 0 ; --i )
    data = data + ( file.getBit() << i ); 
  return data;
}

void removeTree ( Tree * head ) {
  if ( !head ) return;
  if ( head->m_data != -1 ) {
    delete head;
    return;
  }
  removeTree ( head->m_left );
  removeTree ( head->m_right );
  delete head;
}

bool makeTree ( Tree *& root, CIFile & file ) {
  if ( file.getBit() == 1 ) {
    if ( !file.getSuccess() ) return false;
    root->m_data = getTreeChar ( file );
    if ( root->m_data < 0 ) return false;
    return true;
  }

  if ( !file.getSuccess() ) return false;
  root->m_left = Tree::makeNode (-1);
  root->m_right = Tree::makeNode (-1);
  return makeTree ( root->m_left, file ) && makeTree ( root->m_right, file );
}

int getChunk ( CIFile & inF ) {
  int chunkSize = 0;
  bool check = inF.getBit();

  if ( ! inF.getSuccess() ) return -1;

  if ( check ) return 4096;
  else
    for ( int i = 11 ; i >= 0 ; --i ) {
      chunkSize = chunkSize + ( inF.getBit() << i );
      if ( ! inF.getSuccess() ) return -1;
    }
  return chunkSize;
}

char loadChar ( CIFile & inF, Tree * tmpRoot ) {
  while ( tmpRoot->m_data == -1 ) {
    if ( inF.getBit ( ) )
      tmpRoot = tmpRoot->m_right;
    else
      tmpRoot = tmpRoot->m_left;
    if ( ! inF.getSuccess() ) return -1;
  }
  return tmpRoot->m_data;
}

bool readFileIn ( CIFile & inF, COFile & outF,
                  Tree * rootData ) {

  int loaded = 4096, chunkMax = 4096;
  auto tmpRoot = rootData;
  bool lastChunk = false;
  char foo;

  while ( loaded <= chunkMax ) {
    if ( ( loaded == chunkMax ) && ! lastChunk ) {
      chunkMax = getChunk ( inF );
      if ( chunkMax == -1 ) return false;
      loaded = 0;
      if ( chunkMax < 4096 ) {
        lastChunk = true;
        loaded = 1;
      }
    }

    if ( chunkMax == 0 ) return true;

    foo = loadChar ( inF, tmpRoot );
    if ( foo == -1 ) return false;
    if ( ! outF.writeData ( &foo ) ) return false;
    loaded++;
  }

  if ( inF.is.fail() ) 
    return false; 
  return true;
}

bool decompressFile ( const char * inFileName, const char * outFileName ) {
  CIFile fileIn ( inFileName );

  if ( !fileIn.is.good() ) return false;

  auto rootTree = new Tree (-1);
  if ( !makeTree ( rootTree, fileIn ) ) {
    removeTree ( rootTree );
    fileIn.closeFile ( );
    return false; 
  }

  COFile fileOut ( outFileName );

  bool check = readFileIn ( fileIn, fileOut, rootTree );
 
  removeTree ( rootTree );
  fileIn.closeFile ( ); 
  fileOut.closeFile ( );

  if ( check ) return true;
  return false;
}

bool compressFile ( const char * inFileName, const char * outFileName ) {
  // keep this dummy implementation (no bonus) or implement the compression (bonus)
  return false;
}
#ifndef __PROGTEST__
bool identicalFiles ( const char * fileName1, const char * fileName2 ) {
  // todo
  return true;
}

int main ( void ) {
  // decompressFile ( "tests/test5.huf", "tempfile" );

  assert ( decompressFile ( "tests/test0.huf", "tempfile" ) );
  assert ( identicalFiles ( "tests/test0.orig", "tempfile" ) );

  assert ( decompressFile ( "tests/test1.huf", "tempfile" ) );
  assert ( identicalFiles ( "tests/test1.orig", "tempfile" ) );

  assert ( decompressFile ( "tests/test2.huf", "tempfile" ) );
  assert ( identicalFiles ( "tests/test2.orig", "tempfile" ) );

  assert ( decompressFile ( "tests/test3.huf", "tempfile" ) );
  assert ( identicalFiles ( "tests/test3.orig", "tempfile" ) );

  assert ( decompressFile ( "tests/test4.huf", "tempfile" ) );
  assert ( identicalFiles ( "tests/test4.orig", "tempfile" ) );

  assert ( ! decompressFile ( "tests/test5.huf", "tempfile" ) );

  assert ( decompressFile ( "helps/in_4530242.bin", "tempfile" ) );
  assert ( decompressFile ( "helps/in_4530731.bin", "tempfile" ) );
  assert ( decompressFile ( "helps/in_4532162.bin", "tempfile" ) );
  assert ( ! decompressFile ( "helps/in_4529638.bin", "tempfile" ) );
  assert ( ! decompressFile ( "helps/broken_ascii.huf", "tempfile" ) ); // debug needed
  assert ( ! decompressFile ( "helps/all_zeroes.huf", "tempfile" ) );
  assert ( decompressFile ( "helps/test7.huf", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra0.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra0.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra1.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra1.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra2.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra2.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra3.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra3.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra4.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra4.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra5.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra5.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra6.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra6.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra7.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra7.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra8.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra8.orig", "tempfile" ) );

  // assert ( decompressFile ( "tests/extra9.huf", "tempfile" ) );
  // assert ( identicalFiles ( "tests/extra9.orig", "tempfile" ) );

  return 0;
}
#endif /* __PROGTEST__ */


// #ifndef __PROGTEST__
// #include <cstring>
// #include <cstdlib>
// #include <cstdio>
// #include <cctype>
// #include <climits>
// #include <cassert>
// #include <cstdint>
// #include <iostream>
// #include <iomanip>
// #include <fstream>
// #include <sstream>
// #include <map>
// #include <vector>
// #include <algorithm>
// #include <set>
// #include <queue>
// #include <memory>
// #include <functional>
// #include <stdexcept>
// using namespace std;
// #endif /* __PROGTEST__ */

// using namespace std;

// class CIFile {
//   private:
//     char m_byte; 
//     bool m_buffer[8];
//     int m_used = 8;
//     const char * m_inF;
//     bool m_success = true;
//     string m_utf8;
//   public:
//     ifstream is;
//     CIFile ( const char * m_inF ) 
//     : is ( m_inF , ios::in | ios::binary ) {
//     }

//     void closeFile ( ) {
//       is.close ();
//     }

//     bool getByte ( ) {
//       if ( ! is.get( m_byte ) ) return false;
//       for ( int i = 7 ; i >= 0 ; --i )
//         m_buffer[7-i] = ((m_byte >> i) & 1);
//       return true;
//     }

//     bool getBit ( ) {
//       if ( m_used == 8 ) {
//         if ( !getByte() ) return { m_success = false };
//         m_used = 0;
//       }
//       return m_buffer[m_used++];
//     }

//     bool getSuccess ( ) {
//       return m_success;
//     }

//     void printByte ( ) const {
//       cout << "\nByte ";
//       for ( int i = 0 ; i < 8 ; ++i )
//         cout << m_buffer[i];
//       cout << endl;
//     }
// };

// struct Tree {
//   string m_data;
//   Tree * m_left;
//   Tree * m_right;

//   Tree ( string initVal ) 
//   : m_data (""), 
//     m_left (nullptr),
//     m_right (nullptr) {
//     }
  
//   static Tree * makeNode ( string m_data ) {
//     Tree * m_node = new Tree (m_data);
//     return m_node;
//   }
// };

// class COFile { 
//   private:
//     const char * m_outF;
//   public:
//     ofstream os;
//     COFile ( const char * m_outF ) 
//     : os ( m_outF ) {       
//     }

//     bool writeData ( string data ) {
//       return os << data ? true : false; // !! os.write ( data, 1 );
//     }

//     void closeFile ( ) {
//       os.close();
//     }
// };

// char getTreeChar ( CIFile & file ) {
//   char data = 0;
//   for ( int i = 7 ; i >= 0 ; --i )
//     data = data + ( file.getBit() << i ); 
//   return data;
// }

// char toCData ( CIFile & file ) {
//   char tmp = 0;
//   for ( int i = 7 ; i >= 0 ; --i )
//     tmp = tmp + ( file.getBit() << i );
//   return tmp;
// }

// bool toCDataArray ( CIFile & file, int to, char * cData) {
//   for ( int i = 1 ; i <= to ; i++ ) {
//     cData[i] = toCData ( file );
//     if ( ! ( ( ( cData[i] >> 7 ) & 1 ) 
//         && !( cData[i] >> 6 ) & 1 ) ) { //10xxxxxx
//       return false;
//     }
//   }
//   return true;
// }

// bool getTreeUTF8 ( CIFile & file, string & data ) {
//   char cData[5] = {0};
//   cData[0] = toCData ( file );

//   if ( ~(cData[0] >> 7 ) & 1 ) { //0xxxxxxx
//     data += cData;
//   }
//   else if ( ( cData[0] >> 6 ) & 1 ) {
//     if ( ~( cData[0] >> 5 ) & 1 ) { //110xxxxx
//       if ( ! toCDataArray ( file, 1, cData ) ) return false;
//       data += cData;
//     }
//     else if ( ~( cData[0] >> 4 ) & 1 ) { //1110xxxx
//       if ( ! toCDataArray ( file, 2, cData ) ) return false;
//       data += cData;
//     }
//     else if ( ~( cData[0] >> 3 ) & 1 ) { //11110xxx 
//       if ( ! toCDataArray ( file, 3, cData ) ) return false;
//       data += cData;
//     }
//     else return false;
//   }
//   else return false;

//   return file.getSuccess();
// }

// void removeTree ( Tree * head ) {
//   if ( !head ) return;
//   if ( head->m_data != "" ) {
//     delete head;
//     return;
//   }
//   removeTree ( head->m_left );
//   removeTree ( head->m_right );
//   delete head;
// }

// bool makeTree ( Tree *& root, CIFile & file ) {
//   if ( file.getBit() == 1 ) {
//     if ( !file.getSuccess() ) return false;
//     if ( !getTreeUTF8 ( file, root->m_data ) ) 
//       return false;
//     return true;
//   }

//   if ( !file.getSuccess() ) return false;
//   root->m_left = Tree::makeNode ("");
//   root->m_right = Tree::makeNode ("");
//   return makeTree ( root->m_left, file ) 
//          && makeTree ( root->m_right, file );
// }

// int getChunk ( CIFile & inF ) {
//   int chunkSize = 0;
//   bool check = inF.getBit();

//   if ( ! inF.getSuccess() ) return -1;

//   if ( check ) return 4096;
//   else
//     for ( int i = 11 ; i >= 0 ; --i ) {
//       chunkSize = chunkSize + ( inF.getBit() << i );
//       if ( ! inF.getSuccess() ) return -1;
//     }
//   return chunkSize;
// }

// string loadUTF8 ( CIFile & inF, Tree * tmpRoot ) {
//   while ( tmpRoot->m_data == "" ) {
//     if ( inF.getBit ( ) )
//       tmpRoot = tmpRoot->m_right;
//     else
//       tmpRoot = tmpRoot->m_left;
//     if ( ! inF.getSuccess() ) return "";
//   }
//   return tmpRoot->m_data;
// }

// bool readFileIn ( CIFile & inF, COFile & outF,
//                   Tree * rootData ) {

//   int loaded = 4096, chunkMax = 4096;
//   auto tmpRoot = rootData;
//   bool lastChunk = false;
//   string foo;

//   while ( loaded <= chunkMax ) {
//     if ( ( loaded == chunkMax ) && ! lastChunk ) {
//       chunkMax = getChunk ( inF );
//       if ( chunkMax == -1 ) return false;
//       loaded = 0;
//       if ( chunkMax < 4096 ) {
//         lastChunk = true;
//         loaded = 1;
//       }
//     }

//     if ( chunkMax == 0 ) return true;

//     foo = loadUTF8 ( inF, tmpRoot );
//     if ( foo == "" ) return false;
//     if ( ! outF.writeData ( foo ) ) return false;
//     loaded++;
//   }

//   if ( inF.is.fail() ) 
//     return false; 
//   return true;
// }

// // debug
// void printBT(const std::string& prefix, const Tree * node, bool isLeft)
// {
//     if (node != nullptr)
//     {
//         std::cout << prefix;
//         std::cout << (isLeft ? "|--" : "L--");
//         // print the value of the node
//         std::cout << node->m_data << std::endl;
//         // enter the next tree level - left and right branch
//         printBT(prefix + (isLeft ? "|   " : "    "), node->m_right, true);
//         printBT(prefix + (isLeft ? "|   " : "    "), node->m_left, false);
//     }
// }

// void printBT(const Tree * node)
// {
//     printBT("", node, false);
// }
// // debug

// bool decompressFile ( const char * inFileName, const char * outFileName ) {
//   CIFile fileIn ( inFileName );

//   // if ( !fileIn.is.good() ) return false;

//   auto rootTree = new Tree ("");
//   if ( !makeTree ( rootTree, fileIn ) ) {
//     removeTree ( rootTree );
//     fileIn.closeFile ( );
//     return false; 
//   }

//   printBT ( rootTree );

//   COFile fileOut ( outFileName );

//   bool check = readFileIn ( fileIn, fileOut, rootTree );
 
//   removeTree ( rootTree );
//   fileIn.closeFile ( ); 
//   fileOut.closeFile ( );

//   if ( check ) return true;
//   return false;
// }

// bool compressFile ( const char * inFileName, const char * outFileName ) {
//   // keep this dummy implementation (no bonus) or implement the compression (bonus)
//   return false;
// }
// #ifndef __PROGTEST__
// bool identicalFiles ( const char * fileName1, const char * fileName2 ) {
//   // todo
//   return true;
// }

// int main ( void ) {

//   // assert ( decompressFile ( "tests/test0.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test0.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test1.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test1.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test2.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test2.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test3.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test3.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test4.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test4.orig", "tempfile" ) );

//   // assert ( ! decompressFile ( "tests/test5.huf", "tempfile" ) );

//   // assert ( decompressFile ( "helps/in_4530242.bin", "tempfile" ) );
//   // assert ( decompressFile ( "helps/in_4530731.bin", "tempfile" ) );
//   // assert ( decompressFile ( "helps/in_4532162.bin", "tempfile" ) );
//   // assert ( ! decompressFile ( "helps/in_4529638.bin", "tempfile" ) );
//   // assert ( ! decompressFile ( "helps/broken_ascii.huf", "tempfile" ) );
//   // assert ( ! decompressFile ( "helps/all_zeroes.huf", "tempfile" ) );
//   assert ( decompressFile ( "helps/test7.huf", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra0.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra0.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra1.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra1.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra2.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra2.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra3.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra3.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra4.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra4.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra5.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra5.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra6.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra6.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra7.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra7.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra8.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra8.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra9.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra9.orig", "tempfile" ) );

//   return 0;
// }
// #endif /* __PROGTEST__ */

// #ifndef __PROGTEST__
// #include <cstring>
// #include <cstdlib>
// #include <cstdio>
// #include <cctype>
// #include <climits>
// #include <cassert>
// #include <cstdint>
// #include <iostream>
// #include <iomanip>
// #include <fstream>
// #include <sstream>
// #include <map>
// #include <vector>
// #include <algorithm>
// #include <set>
// #include <queue>
// #include <memory>
// #include <functional>
// #include <stdexcept>
// using namespace std;
// #endif /* __PROGTEST__ */

// using namespace std;

// class CIFile {
//   private:
//     char m_byte; 
//     bool m_buffer[8];
//     int m_used = 8;
//     const char * m_inF;
//     bool m_success = true;
//     string m_utf8;
//   public:
//     ifstream is;
//     CIFile ( const char * m_inF ) 
//     : is ( m_inF , ios::in | ios::binary ) {
//     }

//     void closeFile ( ) {
//       is.close ();
//     }

//     bool getByte ( ) {
//       if ( ! is.get( m_byte ) ) return false;
//       for ( int i = 7 ; i >= 0 ; --i )
//         m_buffer[7-i] = ((m_byte >> i) & 1);
//       return true;
//     }

//     bool getBit ( ) {
//       if ( m_used == 8 ) {
//         if ( !getByte() ) return { m_success = false };
//         m_used = 0;
//       }
//       return m_buffer[m_used++];
//     }

//     bool getSuccess ( ) {
//       return m_success;
//     }

//     void printByte ( ) const {
//       cout << "\nByte ";
//       for ( int i = 0 ; i < 8 ; ++i )
//         cout << m_buffer[i];
//       cout << endl;
//     }
// };

// struct Tree {
//   vector <char> m_data;
//   Tree * m_left;
//   Tree * m_right;

//   Tree ( ) 
//   : m_left (nullptr),
//     m_right (nullptr) {
//     }

// };

// class COFile { 
//   private:
//     const char * m_outF;
//   public:
//     ofstream os;
//     COFile ( const char * m_outF ) 
//     : os ( m_outF ) {       
//     }

//     bool writeData ( data ) {
//       return os << data ? true : false; // !! os.write ( data, 1 );
//     }

//     void closeFile ( ) {
//       os.close();
//     }
// };

// char getTreeChar ( CIFile & file ) {
//   char data = 0;
//   for ( int i = 7 ; i >= 0 ; --i )
//     data = data + ( file.getBit() << i ); 
//   return data;
// }

// char toCData ( CIFile & file ) {
//   char tmp = 0;
//   for ( int i = 7 ; i >= 0 ; --i )
//     tmp = tmp + ( file.getBit() << i );
//   return tmp;
// }

// bool toCDataArray ( CIFile & file, int to, vector <char> & cData) {
//   for ( int i = 1 ; i <= to ; i++ ) {
//     cData[i] = toCData ( file );
//     if ( ! ( ( ( cData[i] >> 7 ) & 1 ) 
//         && !( cData[i] >> 6 ) & 1 ) ) { //10xxxxxx
//       return false;
//     }
//   }
//   return true;
// }

// bool getTreeUTF8 ( CIFile & file, vector <char> & data ) {
//   data[0] = toCData ( file );

//   if ( ~(data[0] >> 7 ) & 1 ) { //0xxxxxxx
//   }
//   else if ( ( data[0] >> 6 ) & 1 ) {
//     if ( ~( data[0] >> 5 ) & 1 ) { //110xxxxx
//       if ( ! toCDataArray ( file, 1, data ) ) return false;
//     }
//     else if ( ~( data[0] >> 4 ) & 1 ) { //1110xxxx
//       if ( ! toCDataArray ( file, 2, data ) ) return false;
//     }
//     else if ( ~( data[0] >> 3 ) & 1 ) { //11110xxx 
//       if ( ! toCDataArray ( file, 3, data ) ) return false;
//     }
//     else return false;
//   }
//   else return false;

//   return file.getSuccess();
// }

// void removeTree ( Tree * head ) {
//   if ( !head ) return;
//   if ( head->m_data.empty() ) {
//     delete head;
//     return;
//   }
//   removeTree ( head->m_left );
//   removeTree ( head->m_right );
//   delete head;
// }

// bool makeTree ( Tree *& root, CIFile & file ) {
//   if ( file.getBit() == 1 ) {
//     if ( !file.getSuccess() ) return false;
//     if ( !getTreeUTF8 ( file, root->m_data ) ) 
//       return false;
//     return true;
//   }

//   if ( !file.getSuccess() ) return false;
//   root->m_left = new Tree ();
//   root->m_right = new Tree ();
//   return makeTree ( root->m_left, file ) 
//          && makeTree ( root->m_right, file );
// }

// int getChunk ( CIFile & inF ) {
//   int chunkSize = 0;
//   bool check = inF.getBit();

//   if ( ! inF.getSuccess() ) return -1;

//   if ( check ) return 4096;
//   else
//     for ( int i = 11 ; i >= 0 ; --i ) {
//       chunkSize = chunkSize + ( inF.getBit() << i );
//       if ( ! inF.getSuccess() ) return -1;
//     }
//   return chunkSize;
// }

// vector <char> loadUTF8 ( CIFile & inF, Tree * tmpRoot ) {
//   while ( tmpRoot->m_data.empty() ) {
//     if ( inF.getBit ( ) )
//       tmpRoot = tmpRoot->m_right;
//     else
//       tmpRoot = tmpRoot->m_left;
//     if ( ! inF.getSuccess() ) 
//       return vector <char> ();
//   }
//   return tmpRoot->m_data;
// }

// bool readFileIn ( CIFile & inF, COFile & outF,
//                   Tree * rootData ) {

//   int loaded = 4096, chunkMax = 4096;
//   auto tmpRoot = rootData;
//   bool lastChunk = false;
//   vector <char> foo;

//   while ( loaded <= chunkMax ) {
//     if ( ( loaded == chunkMax ) && ! lastChunk ) {
//       chunkMax = getChunk ( inF );
//       if ( chunkMax == -1 ) return false;
//       loaded = 0;
//       if ( chunkMax < 4096 ) {
//         lastChunk = true;
//         loaded = 1;
//       }
//     }

//     if ( chunkMax == 0 ) return true;

//     foo = loadUTF8 ( inF, tmpRoot );
//     if ( foo.empty() ) return false;
//     if ( ! outF.writeData ( foo ) ) return false;
//     loaded++;
//   }

//   if ( inF.is.fail() ) 
//     return false; 
//   return true;
// }

// // debug
// void printBT(const std::string& prefix, const Tree * node, bool isLeft)
// {
//     if (node != nullptr)
//     {
//         std::cout << prefix;
//         std::cout << (isLeft ? "|--" : "L--");
//         // print the value of the node
//         std::cout << node->m_data << std::endl;
//         // enter the next tree level - left and right branch
//         printBT(prefix + (isLeft ? "|   " : "    "), node->m_right, true);
//         printBT(prefix + (isLeft ? "|   " : "    "), node->m_left, false);
//     }
// }

// void printBT(const Tree * node)
// {
//     printBT("", node, false);
// }
// // debug

// bool decompressFile ( const char * inFileName, const char * outFileName ) {
//   CIFile fileIn ( inFileName );

//   // if ( !fileIn.is.good() ) return false;

//   auto rootTree = new Tree ( );
//   if ( !makeTree ( rootTree, fileIn ) ) {
//     removeTree ( rootTree );
//     fileIn.closeFile ( );
//     return false; 
//   }

//   printBT ( rootTree );

//   COFile fileOut ( outFileName );

//   bool check = readFileIn ( fileIn, fileOut, rootTree );
 
//   removeTree ( rootTree );
//   fileIn.closeFile ( ); 
//   fileOut.closeFile ( );

//   if ( check ) return true;
//   return false;
// }

// bool compressFile ( const char * inFileName, const char * outFileName ) {
//   // keep this dummy implementation (no bonus) or implement the compression (bonus)
//   return false;
// }
// #ifndef __PROGTEST__
// bool identicalFiles ( const char * fileName1, const char * fileName2 ) {
//   // todo
//   return true;
// }

// int main ( void ) {

//   // assert ( decompressFile ( "tests/test0.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test0.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test1.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test1.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test2.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test2.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test3.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test3.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/test4.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/test4.orig", "tempfile" ) );

//   // assert ( ! decompressFile ( "tests/test5.huf", "tempfile" ) );

//   // assert ( decompressFile ( "helps/in_4530242.bin", "tempfile" ) );
//   // assert ( decompressFile ( "helps/in_4530731.bin", "tempfile" ) );
//   // assert ( decompressFile ( "helps/in_4532162.bin", "tempfile" ) );
//   // assert ( ! decompressFile ( "helps/in_4529638.bin", "tempfile" ) );
//   // assert ( ! decompressFile ( "helps/broken_ascii.huf", "tempfile" ) );
//   // assert ( ! decompressFile ( "helps/all_zeroes.huf", "tempfile" ) );
//   assert ( decompressFile ( "helps/test7.huf", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra0.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra0.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra1.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra1.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra2.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra2.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra3.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra3.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra4.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra4.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra5.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra5.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra6.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra6.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra7.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra7.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra8.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra8.orig", "tempfile" ) );

//   // assert ( decompressFile ( "tests/extra9.huf", "tempfile" ) );
//   // assert ( identicalFiles ( "tests/extra9.orig", "tempfile" ) );

//   return 0;
// }
// #endif /* __PROGTEST__ */
