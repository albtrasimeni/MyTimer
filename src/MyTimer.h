#ifndef MYTIMER_H
#define MYTIMER_H

#include <Arduino.h>

/**
 * @class MyTimer
 * @brief Gestore di tempo non bloccante professionale.
 * * A differenza del delay(), questa classe permette all'ESP32 di continuare 
 * l'esecuzione del loop() mentre attende la scadenza di un intervallo.
 * Include logiche avanzate per la sincronizzazione temporale (Anti-Drift).
 */
class MyTimer
{
private:
    unsigned long _intervallo; ///< Durata della pausa desiderata (in ms)
    unsigned long _t1;         ///< Il "punto zero": timestamp dell'ultimo scatto avvenuto
    int _priority;             ///< Livello di importanza (utile per scheduler personalizzati)
    bool _active;              ///< Flag di stato: indica se il timer sta contando o è in pausa

public:
    /**
     * @brief Costruttore predefinito.
     * Crea un oggetto timer inizialmente inattivo per evitare scatti spuri all'avvio.
     */
    MyTimer() : _intervallo(0), _t1(0), _priority(0), _active(false) {}

    /**
     * @brief Avvia il cronometro o ne resetta uno esistente.
     * * @param ms Durata dell'intervallo in millisecondi (es. 1000 per 1 secondo).
     * @param prio Opzionale: assegna un peso al task (0 = default, valori alti = alta priorità).
     */
    void start(unsigned long ms, int prio = 0)
    {
        _intervallo = ms;
        _priority = prio;
        _active = true;
        _t1 = millis(); // Fissiamo il punto di partenza al tempo attuale dell'accensione
    }

    /**
     * @brief Disattiva il timer.
     * Una volta fermato, il metodo check() restituirà sempre 'false', 
     * ignorando il passare del tempo finché non viene richiamato start().
     */
    void stop()
    {
        _active = false;
    }

    /**
     * @brief Il "motore" del timer: verifica se è ora di eseguire il task.
     * * @return true se il tempo è scaduto, false in tutti gli altri casi.
     * * NOTA TECNICA: 
     * 1. Gestione Overflow: La sottrazione (millis() - _t1) in C++ con numeri 
     * unsigned long garantisce il funzionamento corretto anche quando 
     * millis() ricomincia da zero (ogni 49.7 giorni).
     * * 2. Correzione del Drift (Deriva): Se il loop() è lento e il timer scatta 
     * in ritardo, facendo '_t1 += _intervallo' invece di '_t1 = millis()',
     * il timer "recupera" il ritardo al giro successivo, mantenendo il 
     * ritmo perfetto a lungo termine.
     */
    bool check()
    {
        // Se il timer è spento o l'intervallo è zero, non deve fare nulla
        if (!_active || _intervallo == 0)
        {
            return false;
        }

        // Verifica se la differenza di tempo è superiore o uguale all'intervallo impostato
        if (millis() - _t1 >= _intervallo)
        {
            /* * AGGIORNAMENTO ANTI-DRIFT:
             * Non impostiamo _t1 al tempo attuale, ma aggiungiamo l'intervallo.
             * Esempio: se dovevo scattare a 1000ms ma il loop era occupato e scatto a 1005ms,
             * il prossimo scatto sarà calcolato da 1000+intervallo, non da 1005.
             */
            _t1 += _intervallo;
            return true;
        }
        return false;
    }

    // ============================================================
    // 🟦 METODI DI UTILITÀ (GETTER E SETTER)
    // ============================================================

    /**
     * @brief Cambia la priorità del timer senza fermarlo.
     * @param p Nuovo valore di priorità.
     */
    void setPriority(int p)
    {
        _priority = p;
    }

    /**
     * @brief Legge la priorità impostata.
     * @return Il valore intero della priorità.
     */
    int getPriority() const
    {
        return _priority;
    }

    /**
     * @brief Cambia il tempo di attesa "al volo".
     * @param ms Nuovo intervallo in millisecondi.
     * Utile se vuoi velocizzare o rallentare un invio dati (es. ThingSpeak) in base a eventi.
     */
    void setInterval(unsigned long ms)
    {
        _intervallo = ms;
    }

    /**
     * @brief Restituisce l'intervallo attualmente configurato.
     * @return Millisecondi (unsigned long).
     */
    unsigned long getInterval() const
    {
        return _intervallo;
    }

    /**
     * @brief Controlla se il timer è acceso o spento (stop).
     * @return true se attivo, false se in pausa.
     */
    bool isActive() const
    {
        return _active;
    }

    /**
     * @brief Calcola quanto tempo manca esattamente al prossimo "scatto".
     * * @return Millisecondi rimanenti. 
     * Restituisce 0 se il tempo è già scaduto o se il timer è spento.
     * Molto utile per mostrare conti alla rovescia su display o log.
     */
    unsigned long remaining() const
    {
        // Se il timer è fermo, non c'è una scadenza imminente
        if (!_active) return 0;

        unsigned long passati = millis() - _t1;

        // Se abbiamo già superato l'intervallo (ma check() non è ancora stato chiamato),
        // il tempo residuo è zero. Altrimenti facciamo la differenza.
        return (passati >= _intervallo) ? 0 : (_intervallo - passati);
    }
};  
#endif