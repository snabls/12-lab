# Modifiche alla playlist doppiamente collegata

## Problema nel codice originale

Nel codice iniziale, `insert_song()` e `remove_last_song()` non mantenevano correttamente i collegamenti `prev` e `next` della lista.

In una lista doppiamente collegata, ogni nodo deve rispettare queste condizioni:

- Se il nodo non è il primo: `nodo->prev->next == nodo`.
- Se il nodo non è l'ultimo: `nodo->next->prev == nodo`.
- Il primo nodo deve avere `prev == NULL`.
- L'ultimo nodo deve avere `next == NULL`.
- `playlist->head` e `playlist->tail` devono puntare rispettivamente al primo e all'ultimo nodo.

## Modifica di `insert_song()`

Sono stati aggiunti i seguenti casi:

1. **Lista vuota**
   - Il nuovo nodo viene impostato come unico elemento.
   - `prev` e `next` vengono impostati a `NULL`.

2. **Titolo cercato non presente**
   - Il nuovo nodo viene aggiunto in coda.
   - L'ultimo nodo esistente viene collegato al nuovo nodo.
   - `tail` viene aggiornato al nuovo nodo.

3. **Inserimento dopo un nodo esistente**
   - Il nuovo nodo viene collegato sia al nodo precedente sia al successivo.
   - Si aggiorna anche `nodo->next->prev`, quando il nuovo nodo non è l'ultimo.
   - Se viene inserito alla fine, `tail` viene aggiornato.

Questa modifica evita puntatori `prev` mancanti o rimasti obsoleti.

## Modifica di `remove_last_song()`

La ricerca avviene partendo da `tail` e procedendo con `prev`, dato che la rimozione cerca il nodo in una lista doppiamente collegata.

Dopo aver trovato il nodo:

- Il nodo precedente viene collegato al nodo successivo.
- Il nodo successivo viene collegato al nodo precedente.
- Se si rimuove il primo nodo, `head` viene aggiornato.
- Se si rimuove l'ultimo nodo, `tail` viene aggiornato.
- Il nodo viene liberato solo dopo avere aggiornato tutti i collegamenti.

Questo impedisce che i nodi rimanenti mantengano un puntatore verso memoria già liberata.

## Errore del codice vecchio

Nel codice precedente, la rimozione poteva lasciare la lista in uno stato incoerente. Per esempio, poteva accadere che:

- `tail` continuasse a puntare verso un nodo non valido;
- un nodo rimanente facesse riferimento con `next` o `prev` al nodo già liberato;
- `destroy_playlist()` attraversasse un collegamento già non valido;
- lo stesso indirizzo di memoria venisse liberato due volte.

La seconda liberazione produceva l'errore:

```text
free(): double free detected in tcache
```

Questo è il motivo per cui il programma poteva terminare con un `double free` dopo aver stampato correttamente la lista.

Il problema non era necessariamente in `destroy_playlist()`: era causato principalmente dagli aggiornamenti errati effettuati prima da inserimento e rimozione.

## `destroy_playlist()`

In base alla proposta iniziale, `destroy_playlist()` non è stato modificato.

La versione attuale salvata nel file libera ogni nodo partendo da `head`, conserva il puntatore al nodo successivo prima della chiamata a `free()` e resetta infine `head` e `tail`. Questa forma è corretta perché evita di perdere il riferimento al successivo durante la distruzione.

## Risultato atteso

Dopo le modifiche:

- I puntatori della lista rimangono coerenti.
- Le operazioni di stampa e rimozione non attraversano memoria liberata.
- `destroy_playlist()` può liberare una volta ogni nodo.
- Il programma termina senza `double free` e senza errori di compilazione.
