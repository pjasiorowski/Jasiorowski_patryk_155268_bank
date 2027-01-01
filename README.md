# Bank - temat 8

Autor: Patryk Jasiorowski, 155268

Symulacja oddziału banku na procesach 

## Uruchomienie

       make
    ./dyrektor N liczba_klientow L1 L2 L3

Przykład: `./dyrektor 10 25 5 3 2`

## Stan prac

- [x] pamięć dzielona i semafory
- [x] tworzenie klientów przez fork() i exec()
- [x] limit N klientów w budynku
- [ ] stanowiska i kolejki
- [ ] biletomaty
- [ ] limity przyjęć
- [ ] sygnały 1 i 2
