//bozza di bozza

// Imposta un nuovo orario e simula il programma giornaliero
void Time::setTime(int h, int min) {

    if (!checkTime(h, min)) {
        throw std::invalid_argument("Orario non valido");
    }
    if (!isFutureTime(h, min)) {
        throw std::invalid_argument("L'orario deve essere nel futuro");
    }

    // Simula il passaggio del tempo e aggiorna l'orario
    simulateDay(h, min);

    // Aggiorna l'orario corrente
    ora = h;
    minuti = min;
    currentTime = formatTime(ora, minuti);
}
