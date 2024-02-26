package lab02; // plne kvalifikovane jmeno

// trida (class): mraky instanci vs vycet (enum): omezeny verzum instanci (karty -> 4 barvy)
// hluboka kopie na prvni urovni

public class Main {
    public static void main(String[] args) throws Exception {
        // System.out.println("Hello, World!");
        Notebook ntb1 = new Notebook("Lenovo", 10000, NotebookCategory.GAMING);
        Notebook ntb2 = new Notebook("Asus", 15000, NotebookCategory.PROFESSIONAL);

        System.out.println(ntb1);
        System.out.println(ntb2);

        ImmutableNotebook iNtb1 = new ImmutableNotebook("Lenovo", 10000, NotebookCategory.GAMING);
        ImmutableNotebook iNtb2 = new ImmutableNotebook("Asus", 15000, NotebookCategory.PROFESSIONAL);

        System.out.println(iNtb1);
        System.out.println(iNtb2);

        iNtb2 = iNtb2.withPrice(90000);
    
        System.out.println(iNtb2);
    }
}

