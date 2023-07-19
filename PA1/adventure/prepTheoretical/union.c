#include <stdio.h>

#define MAXDELKA 21

union identifikace {
	char RC[12];              /* bude vyplněno, pokud má rodné číslo */
	long long int cisloPasu;  /* pokud ne, musí mít číslo pasu */
};
typedef struct student {
	char maRC;
	char jmeno[MAXDELKA];
	char prijmeni[MAXDELKA];
	float prumer;
	union identifikace id;
} Student;

void vypisStudenta(Student student) { /* vypíše jednoho studenta */
	printf("%20s %20s %.1f ", student.prijmeni, student.jmeno, student.prumer);
    if (student.maRC)
        printf("RC: %s\n", student.id.RC);
    else
    	printf("Cislo pasu: %lld\n", student.id.cisloPasu);
}


void vypisStudenty(Student * st, int pocet) { /* vypíše studenty */
	for (int i = 0;i < pocet; i++)
		vypisStudenta(st[i]);
}

int main(void) {
	Student st[] = {{1,"Antonin", "Prochazka", 1.4, "725505/0258"},
	                {0,"Jurij", "Gagarin", 1.0, 000000007},
	                {1,"Jana", "Vyborna", 1.1, "040512/1234"}
	               };
	vypisStudenty(st,sizeof(st)/sizeof(Student));
    printf("sizeof union is %zd\n", sizeof(st->id));
	return 0;
}