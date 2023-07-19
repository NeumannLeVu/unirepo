#include <iostream>
#include "ccounter.h" //our object from a separate file

enum eoper { op_quit, op_inc, op_dec, op_reset };

eoper menu ( ) { } //get input

int main ( ) {
  CCounter cnt ( 0 );
  std::cout << "Value = " << cnt.Value ( ) << std::endl;

  for ( eoper choice ; ( choice = menu ( ) ) != op_quit ; ) {
    switch ( choice ) {
      case op_inc: cnt.Increment ( ); break;
      case op_dec: cnt.Decrement ( ); break;
      case op_reset: cnt.Reset ( ); break;
    }
    //... to be finished
  }
}