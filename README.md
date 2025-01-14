Comportamenti anomali accettati:
- il set time inizia a stampare gli eventi a partire dalle 00:01, perché il valore "di default" dei tempi di accensione/spegnimento e dei timer sono impostati a mezzanotte

Imprecisioni riscontrate:
- talvolta show riporta le potenze consumate/potenza prodotta errati
- dopo il reset time, alcuni dispositivi già spenti causano la stampa dell'evento "il dispositivo si è spento"

Comportamenti inaspettati:
- sulla macchina virtuale (Ubuntu) il set time stampa sia prima che dopo il nuovo orario attuale.
  ESEMPIO
  >> set time 10:00
  [10:00] L'orario attuale è 10:00
  [10:00] L'orario attuale è 10:00

  Al contrario, su MacOS, dove abbiamo sviluppato il progetto, il comportamento della funzione risulta corretto, come da file di log.
  
