# Bank - temat 8

Autor: Patryk Jasiorowski, 155268

Symulacja oddziału banku na procesach 

## Uruchomienie

    make
    ./dyrektor N liczba_klientow

Przykład: `./dyrektor 10 25`. Przebieg symulacji trafia do pliku `raport.txt`.

## Stan prac

- [x] pamięć dzielona i semafory
- [x] tworzenie klientów przez fork() i exec()
- [x] limit N klientów w budynku
- [ ] stanowiska i kolejki
- [ ] biletomaty
- [ ] limity przyjęć
- [ ] sygnały 1 i 2
