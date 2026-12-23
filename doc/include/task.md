# `include/task.h` — task

## Rôle

Types d’exécution asynchrone : `Logger`, `Progress`, `TaskContext`, `Phase` et `Task`.

## Éléments publics

Les déclarations visibles dans cet en-tête comprennent notamment :

- `class Logger`
- `void line(const std::string& text);              // ajoute une ligne (+ terminal si lance depuis un)`
- `std::vector<std::string> tail(size_t n) const;   // n dernieres lignes`
- `std::string full() const;                        // journal complet`
- `void clear();`
- `enum class Phase { Idle = 0, Download, Pdf, Copy };`
- `struct Progress`
- `void reset();`
- `void beginPhase(Phase p, int newStageTotal = 0);`
- `Phase current() const { return static_cast<Phase>(phase.load()); }`
- `struct TaskContext`
- `bool cancelled() const { return cancelFlag.load(); }`
- `class Task`
- `using Work = std::function<bool(TaskContext&, std::string& error)>;`
- `Task() = default;`
- `~Task();`
- `Task(const Task&) = delete;`
- `Task& operator=(const Task&) = delete;`
- `void start(Work work);       // annule la tache precedente si besoin`
- `void cancel();               // demande l'arret et attend la fin du thread`
- `bool busy() const { return started_ && !done_.load(); }`
- `bool poll();                 // true UNE fois, quand le travail vient de se terminer`
- `bool succeeded() const { return ok_; }`
- `const std::string& error() const { return error_; }`
- `Logger&   log()      { return log_; }`
- `Progress& progress() { return progress_; }`

## Dépendances et liens

Implémentation : `src/core/task.cpp`.

Les structures métier sont décrites dans [`model.md`](model.md), les traitements longs dans [`task.md`](task.md) et les chemins/versions dans [`config.md`](config.md) lorsqu’ils sont concernés.

## Utilisation / précautions

- Inclure cet en-tête plutôt que redéclarer les types ou fonctions.
- Considérer les signatures du fichier `.h` comme le contrat entre unités de compilation.
- Pour le comportement détaillé, consulter le fichier d’implémentation actif indiqué ci-dessus.
