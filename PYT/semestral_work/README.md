# Semestrální práce z předmětu BI-PYT
## Le Vu Neumann

## Instalace
Stáhněte si repozitář. Pro běh hry je potřeba mít nainstalované knihovny `numpy` a `pygame`. Pokud tyto knihovny nemáte, lze spustit příkaz pro instalaci potřebných knihoven, které najdete v `requirements.txt` v kořenovém adresáři.
```shellscript
pip install -r requirments.txt
```
Pro zapnutí hry je potřeba spustit soubor `__main__.py` v adresáři app/.
```shellscript
cd app
python3 __main__.py
```

## Hra
Na začatku hry si volíte jeden ze 3 tří herních režimů tak, že stisknete:
1. `s` pro multiplayer
2. `w` pro single player proti AI engine, budete hrát za bílé
3. `b` pro single player proti AI engine, budete hrát za černé

Cílem hry je dát protivníkovi šach mat (protivníkům král je pod útokem a zároveň se nemůže pohnout nikam jinam). **Král nemůže být sebrán**. Pro více informací ohledně pravidel šachů navštivte: https://en.wikipedia.org/wiki/Rules_of_chess.

Tato implemtace (1.0) je však omezená: 
1. je naimplementováno pouze základní pohyby pro jednotlivé figurky
2. kontroluje se šach, hráč v šachu nemůže udělat jiný tah krom odstranění šachu
3. hra končí šach matem nebo remízou (omezená) 
4. stalemate, neboli remíza je implementovaná pouze pokud **hráč na tahu nemůže udělat tah**, nebo zbyly pouze dvě figurky (na šachovnici zbývá pouze hráčův a protihráčův král) 
5. tato hra obsahuje `castle` a `en passant` pohyby
6. během **pawn promotion** je možné získat **pouze královnu**

## Ovládání
Pokud jste na tahu, vyberete si figurku kliknutím na její pozici a druhým kliknutím zvolíte pozici na kterou chcete, aby se posunula. Pokud při druhém kliknutí kliknete na špatné místo, musíte celý proces opakovat znova. Pokud ale při druhém kliknutí vyberete jinou figurku, která má být na tahu, tak ji rovnou můžete určit finální pozici (dalším kliknutím). 

Pro další ovládání hry můžete stisknout následující klávesy:
1. `z` vrátí předchozí tah, implementován zatím **jen pro multiplayer**
2. `r` vrátí stav hry na začátek včetně výběr herního režimu
3. kliknutím na křížek v pravém horním rohu ukončíte hru

## Testování
Testy lze spustit příkazem v adresáři app.
```shellscript
cd app
pytest
```