#include <stdio.h>

typedef struct {
	//unsigned jeZeleny             :1; /* dvě hodnoty 0, 1 */
	//unsigned int trojka           :3; /* tři bity široká položka, 0, 1, 2, 3, 4, 5, 6, 7 */
	//unsigned                      :3; /* nepojmenovaná položka */
	//signed divnyBit               :1; /* signed = signed int, hodnoty 0 a -1 !!!!! */
	//unsigned                      :0; /* zarovná další položku na celou adresu */
	//unsigned stoDvacetOsmMoznosti :6;
    char houby           :2;
    //char houby2           :3;
    char                 :0;
    int houby3           :8;
    int houby4           :8;       
} Polozka;

int main (void) {
	Polozka p;
	//p.divnyBit = -1;
	//p.stoDvacetOsmMoznosti = 54;
	//printf("Divny bit: %d\n", p.divnyBit);
	printf("Velikost struktury: %zd\n", sizeof(p));
	return 0;
}