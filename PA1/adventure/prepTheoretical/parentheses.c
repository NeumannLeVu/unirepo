#include <stdio.h>
#include <stdlib.h>

void printCZE (const char * name) {
   printf("%s: Ahoj svete!\n", name);
}
void printENG (const char * name) {
   printf("%s: Hello world!\n", name);
}
/* pole o 3 prvcích, prvkem je ukazatel na funkci */
void (* funcPtrArray[3])(const char *) = {
  printCZE, printENG, NULL
};
/* funkce, která vrací ukazatel na funkci */
void  (* funcPtrFunc(int lang))(const char *) {
	if (lang == 0)
		return printCZE;
	else
		return printENG;
}
int main( void ) {
	void (**funcPtrPtr)(const char *);

	/* aplikace operátoru () na prvek pole */
	funcPtrArray[0]("PA1");

	/* aplikace operátoru () na návratovou hodnotu funkce */
	funcPtrFunc(10)("PA2");

	/* aplikace operátoru () na ukazatel na funkci (2 hvězdičkový) */
	for (funcPtrPtr = funcPtrArray; *funcPtrPtr; funcPtrPtr++)
		(*funcPtrPtr)("PA3");
	/* zde jsou první závorky potřeba pro změnu priority (potřebujeme nejprve
	* dereferencovat ukazatel, * má ale nižší prioritu), druhý pár závorek
	* slouží k vyvolání funkce.
	*/
	return 0;
}
