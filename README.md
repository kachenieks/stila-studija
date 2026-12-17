# Stila studija

## Projekta apraksts

Stila studija ir C++ konsoles spēle, kurā spēlētājs iejūtas stilistes lomā. Spēles uzdevums ir izvēlēties katrai klientei piemērotu tērpu, ņemot vērā viņas vēlamo stilu, pasākumu un pieejamo budžetu.

Tērps sastāv no trim elementiem – apģērba, apaviem un aksesuāra. Par katru izveidoto tērpu spēlētājs saņem vērtējumu zvaigznēs un var nopelnīt monētas.

## Projekta mērķis

Projekta mērķis ir izstrādāt funkcionējošu C++ spēli, izmantojot objektorientēto programmēšanu (OOP), datu ielasīšanu un saglabāšanu teksta failos, kā arī Git versiju kontroles sistēmu.

## Galvenās funkcionalitātes

- Jaunas spēles sākšana
- Spēlētāja vārda ievadīšana
- Nejauša klientu izvēle
- Apģērbu, apavu un aksesuāru izvēle
- Tērpa kopējās cenas aprēķināšana
- Tērpa atbilstības novērtēšana
- Zvaigžņu un monētu iegūšana
- Tērpu kataloga apskate
- Rekordu tabulas apskate
- Spēles rezultātu saglabāšana
- Datu pārlasīšana programmas darbības laikā
- Nepareizas ievades un datu kļūdu apstrāde

## Spēles gaita

1. Spēlētājs ievada savu vārdu.
2. Spēle nejauši izvēlas klientes no klientu saraksta.
3. Katrai klientei tiek norādīts pasākums, vēlamais stils un budžets.
4. Spēlētājs izvēlas apģērbu, apavus un aksesuāru.
5. Programma aprēķina tērpa cenu un novērtē tā atbilstību klientes vēlmēm.
6. Spēlētājs saņem zvaigznes un monētas atbilstoši rezultātam.
7. Pēc spēles beigām rezultāts tiek saglabāts rekordu tabulā.

Vienā spēlē ir līdz piecām kārtām. Katrā kārtā iespējams iegūt līdz piecām zvaigznēm.

## Izmantotās tehnoloģijas

- C++17
- C++ Standard Library
- Objektorientētā programmēšana (OOP)
- Makefile
- Git
- GitHub
- Visual Studio Code

## Projekta struktūra

| Fails | Apraksts |
|---|---|
| `main.cpp` | Programmas pirmkods un spēles loģika |
| `items.txt` | Apģērbu, apavu un aksesuāru katalogs |
| `clients.txt` | Klientu informācija |
| `scores.txt` | Spēlētāju rezultāti |
| `Makefile` | Programmas kompilēšana un palaišana |
| `.gitignore` | Git ignorējamo failu saraksts |
| `README.md` | Projekta dokumentācija |

## Objektorientētā programmēšana

Projektā ir izmantotas septiņas klases.

| Klase | Apraksts |
|---|---|
| `Item` | Glabā informāciju par tērpa elementu |
| `Client` | Glabā informāciju par klienti un viņas vēlmēm |
| `Wardrobe` | Nodrošina tērpu kataloga ielasīšanu un pārvaldību |
| `ClientList` | Nodrošina klientu saraksta ielasīšanu |
| `Player` | Glabā spēlētāja informāciju un rezultātus |
| `ScoreBoard` | Nodrošina rekordu saglabāšanu un attēlošanu |
| `Game` | Nodrošina spēles vadību un galveno loģiku |

Klašu atribūti ir privāti (`private`), un piekļuve tiem tiek nodrošināta ar publiskām (`public`) metodēm.

## Datu glabāšana

Spēles dati tiek glabāti teksta failos. Datu pievienošanai, dzēšanai un rediģēšanai nav nepieciešams mainīt programmas pirmkodu vai veikt atkārtotu kompilēšanu.

### Tērpu katalogs – items.txt

Datu formāts:

```text
nosaukums|kategorija|stils|cena|spozums
```

Piemērs:

```text
Roza tilla kleita|apgerbs|romantisks|45|8
Balerinu kurpes|apavi|romantisks|25|5
Perlu kaklarota|aksesuars|elegants|40|9
```

Tērpu kategorijas:

- Apģērbs
- Apavi
- Aksesuāri

Spēlē izmantotie stili:

- Romantisks
- Elegants
- Sportisks
- Ikdienišķs
- Rokīgs
- Universāls

### Klientu saraksts – clients.txt

Datu formāts:

```text
vards|gadijums|stils|budzets
```

Piemērs:

```text
Anna|Randins parka|romantisks|110
Marta|Skolas balle|elegants|200
Liene|Rita skriesana|sportisks|90
```

### Rekordu tabula – scores.txt

Datu formāts:

```text
vards|zvaigznes|monetas
```

Fails tiek automātiski izveidots pēc pirmās pabeigtās spēles. Rekordu tabulā tiek saglabāti desmit labākie rezultāti.

## Kļūdu apstrāde

Programmā ir realizēta kļūdu apstrāde šādām situācijām:

- Datu fails nav atrasts
- Datu failā ir nepilnīgas vai bojātas rindas
- Norādīta neeksistējoša tērpa kategorija
- Norādīta nederīga cena vai budžets
- Norādīta neatbilstoša spožuma vērtība
- Lietotājs ievada neatļautu vērtību
- Spēles sākšanai nav pietiekami daudz datu

Ja tērpu vai klientu datu fails nav atrasts, programma izveido failu ar noklusējuma datiem. Bojātās rindas tiek izlaistas, parādot atbilstošu brīdinājumu.

## Versiju kontrole

Projekta izstrādē tiek izmantota Git versiju kontroles sistēma. Projekta pirmkods tiek glabāts GitHub repozitorijā.

## Projekta statuss

- [x] Programmas pamata struktūra
- [x] Galvenā izvēlne
- [x] Klašu izveide
- [x] Datu ielasīšana no teksta failiem
- [x] Tērpu kataloga izveide
- [x] Spēles loģikas realizācija
- [x] Vērtēšanas sistēma
- [x] Rezultātu saglabāšana
- [x] Rekordu tabula
- [x] Kļūdu apstrāde
- [x] Makefile izveide
- [x] Projekta dokumentācija

## Mācību ietvaros izstrādāja - Katrīna Blažkova