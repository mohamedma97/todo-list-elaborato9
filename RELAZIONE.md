# Relazione Progetto — To-Do List (Elaborato 9)
**studente:**[MohamedMatar]
**Matricola:**[7036196]
**Anno Accademico:**[2024/2025]
## Obiettivo
Realizzare un’applicazione in C++
per la gestione diattivit(*To-Do List*), con funzionalità CRUD (create, read, update, delete) e ricerca, mantenendo i dati persistenti su file di testo.

---

## Scelte
- Separazione logica: classe `TodoList` per la gestione delle attività, classe `FileStorage` per la persistenza su file. 
- Formato di salvataggio testuale con separatore `;` ed escaping per caratteri speciali. 
- Uso di `std::vector` sufficiente per dataset di dimensioni ridotte.
- Interfaccia testuale semplice (CLI) per l’interazione con l’utente. 
## Testing
Sono stati implementati test unitari sulle principali operazioni:
- aggiunta e rimozione (`add`, `remove`),  
- completamento attività (`markDone`),  
- ricerca (`find`, `findByCategory`),  
- salvataggio e caricamento da file (`save`, `load`).  

Tutti i test sono stati eseguiti con successo (0 errori, 0 fallimenti).  

---
## Istruzioni di compilazione ed esecuzione
Il progetto utilizza **CMake** e può essere compilato con Visual Studio 2022.  
Passaggi principali:
1. Estrarre la cartella `todo-app/`.  
2. Da `x64 Native Tools Command Prompt for VS 2022`:
   ```bash
   cd todo-app
   mkdir build
   cd build
   cmake ..
   cmake --build . --config Release
   Release\todo.exe
   ## Esempi di esecuzione

### Screenshot CLI
Esempio di utilizzo dell’applicazione dalla linea di comando:
![Esempio CLI](./screenshots/cli.png)
### File salvato
Dopo il comando `save`, i dati vengono salvati in `data/todos.txt`:
![Esempio File](./screenshots/file.png)
