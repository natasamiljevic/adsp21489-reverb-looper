
# Schroeder Reverb – ADSP-21489 SHARC

## O projektu

Projekat obuhvata implementaciju Schroederovog algoritma 
reverberacije na digitalnom signalnom procesoru ADSP-21489 
SHARC, sa fokusom na analizu memorijskih zahtjeva i 
performansi algoritma pri obradi audio-signala u realnom vremenu.

Kao osnova za implementaciju korišten je AD1939 talk-through 
primjer, koji je proširen algoritmom reverberacije i 
funkcionalnostima za mjerenje broja procesorskih ciklusa.

## Opis izvornih fajlova

### Implementacija reverba

| Fajl | Opis |
|------|------|
| `Main.c` | Inicijalizacija sistema, mjerenje procesorskih ciklusa i pokretanje audio-obrade. |
| `process_audio.c` | Implementacija comb i all-pass filtara, cirkularnih bafera i obrada audio-signala. |
| `reverb.h` | Konfiguracioni parametri i deklaracije funkcija reverba. |
| `app.ldf` | Definisanje memorijske organizacije i smještanje bafera reverba u internu SRAM memoriju. |

Ostali izvorni fajlovi pripadaju originalnom talk-through 
projektu i koriste se za konfiguraciju procesora, audio-kodeka,
SPORT interfejsa i prenos audio-podataka.

## Struktura algoritma

Schroederov reverb realizovan je korištenjem paralelno 
povezanih comb filtara sa povratnom spregom, nakon kojih 
slijede dva kaskadno povezana all-pass filtra.

    Ulazni signal
          |
    Paralelni comb filtri
          |
    Sabiranje i normalizacija
          |
    All-pass filtar 1
          |
    All-pass filtar 2
          |
    Reverberisani signal

Omogućena je promjena broja aktivnih comb filtara radi 
ispitivanja skaliranja računarske složenosti algoritma.

## Parametri implementacije

| Parametar | Vrijednost |
|-----------|------------|
| DSP | ADSP-21489 SHARC |
| Audio-kodek | AD1939 |
| Takt procesorskog jezgra | 400 MHz |
| Frekvencija odabiranja | 48 kHz |
| Koeficijent povratne sprege | 0.7 |
| Osnovni broj comb filtara | 4 |
| Broj all-pass filtara | 2 |
| Maksimalan broj testiranih comb filtara | 12 |
| Dry/Wet odnos | 50/50 |
| Procesorski budžet | približno 8333 ciklusa po okviru |

## Rezultati – interna SRAM memorija


| Broj comb filtara | Ciklusi po odbirku | Iskorištenost budžeta |
|------------------|-------------------|----------------------|
| 1  | 272.03 | 3.26%  |
| 2  | 336.04 | 4.03%  |
| 4  | 464.04 | 5.57%  |
| 8  | 720.04 | 8.64%  |
| 12 | 976.05 | 11.71% |

Rezultati pokazuju približno linearnu zavisnost broja 
procesorskih ciklusa od broja aktivnih comb filtara.


## Pokretanje projekta

Za pokretanje funkcionalne implementacije reverba potrebno je:

1. Uvesti projekat u CrossCore Embedded Studio.
2. Povezati ADSP-21489 EZ-KIT Lite razvojnu ploču.
3. Povezati izvor audio-signala i audio-izlaz.
4. Izvršiti Build Project.
5. Pokrenuti Debug sesiju i izvršavanje programa.

Rezultati mjerenja procesorskih ciklusa prikazuju se u 
konzoli.
