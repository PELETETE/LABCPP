---

## DISCOURS DE SOUTENANCE (6 minutes, 6 slides)

**Structure :**
- **Slides 1-2 : Théorie** (méthode, Newton-Kantorovich, métriques)
- **Slides 3-4 : Pratique** (implémentation, cas tests)
- **Slides 5-6 : Résultats et interprétations** (figures, CQS, CStat, BBl)

---

### PARTIE 1 : THÉORIE (Slides 1-2)

---

### [Slide 1] Introduction et méthode de collocation

Monsieur le Président, chers membres du jury,

Je présente mes travaux sur la **résolution des équations différentielles ordinaires du second ordre par collocation spectrale de Tchebychev**.

**Problème général :**
$$y''(x) = \mathcal{F}(x, y, y'), \quad x \in [-1,1], \qquad y(-1)=\alpha,\; y(1)=\beta$$

**Polynômes de Tchebychev :** $T_n(x) = \cos(n \arccos x)$

**Propriété minimax :** ils éliminent le phénomène de Runge.

**Nœuds de Gauss-Lobatto :** $x_j = \cos(\pi j / N)$ — resserrement aux bords.

**Matrice de différenciation $D$ :**
$$D_{ij} = \frac{c_i}{c_j}\frac{(-1)^{i+j}}{x_i-x_j}\;(i\neq j), \qquad D_{ii} = -\sum_{j\neq i} D_{ij}$$

Ainsi : $\mathbf{y}' = D\mathbf{y}$, $\mathbf{y}'' = D^2\mathbf{y}$.

Les termes non linéaires $\mathcal{F}(x,y,y')$ sont évalués **ponctuellement** aux nœuds — pas d'intégrales complexes.

---

### [Slide 2] Newton-Kantorovich et métriques d'erreur

**Méthode de Newton-Kantorovich :**

Problème discrétisé : $\mathbf{F}(\mathbf{y}) = D^2\mathbf{y} - \mathcal{F}(\mathbf{x}, \mathbf{y}, D\mathbf{y}) = \mathbf{0}$

Itération : $\mathcal{J}(\mathbf{y}^{(k)}) \cdot \delta\mathbf{y}^{(k)} = -\mathbf{F}(\mathbf{y}^{(k)})$, $\mathbf{y}^{(k+1)} = \mathbf{y}^{(k)} + \delta\mathbf{y}^{(k)}$

Jacobien : $\mathcal{J} = D^2 - \text{diag}(\partial\mathcal{F}/\partial y) - \text{diag}(\partial\mathcal{F}/\partial y')\cdot D$

**Convergence quadratique :** 5–15 itérations pour $10^{-14}$.

**Conditions aux limites (Dirichlet) :** Technique du « Bordering » — remplacement des lignes.

**Métrique d'erreur $L^\infty$ :**
$$\|\epsilon\|_\infty = \max_{0 \leq j \leq N} |y_{\text{num}}(x_j) - y_{\text{réf}}(x_j)|$$

Cette métrique garantit qu'**aucun point** dans le domaine ne dépasse la tolérance fixée.

---

### PARTIE 2 : PRATIQUE (Slides 3-4)

---

### [Slide 3] Implémentation logicielle

**Pile logicielle Python :**
- **NumPy** : matrices $D$, $D^2$, opérations vectorisées
- **SciPy** : solveurs SLAE, interpolations
- **Matplotlib** : visualisation

**Architecture du solveur :**
1. Construction de $D$ et $D^2$ (formules de Trefethen)
2. Boucle de Newton : $\mathcal{J}\,\delta\mathbf{y} = -\mathbf{F}(\mathbf{y})$
3. Bordering pour conditions aux limites
4. Critère d'arrêt : $\|\delta\mathbf{y}\|_\infty < 10^{-14}$

**Cas tests :**
- Linéaire : $y'' + y = 0$, $y(1)=1$, $y(-1)=0$
- Quadratique : $y'' - y^2 = -(x^4+2)$, $y(\pm1)=0$, solution exacte $y=-x^2$
- Bratu : $y'' + \lambda e^y = 0$, $y(\pm1)=0$ (non-linéarité exponentielle raide)

**Jacobiens associés :**
| Équation | $\mathcal{F}$ | Jacobien |
|----------|---------------|----------|
| Linéaire | $-y$ | $D^2 + I$ |
| Quadratique | $y^2 + (x^4+2)$ | $D^2 - 2\,\text{diag}(y)$ |
| Bratu | $-\lambda e^y$ | $D^2 + \lambda\,\text{diag}(e^y)$ |

---

### [Slide 4] Résultats : convergence et résidus

**Cas linéaire (Figures A, B, C) :**
- $N=15$ points → erreur $10^{-14}$ (précision machine)
- Convergence exponentielle (Figure B) : Chebyshev vs FD → écart $10^{10}$ !
- Résidus inter-nœuds (Figure C) : Chebyshev → $10^{-14}$ (bruit), FD → $10^{-2}$ oscillatoire

**Cas quadratique (Figures D, E, F) :**
- Newton converge en **5 itérations** jusqu'à $6,99\times10^{-15}$
- Convergence spectrale maintenue (Figure E)
- Résidus identiques à ceux du cas linéaire (Figure F)

**CQS - Certificat de qualité spectrale (inter-nœuds) :**
Vérification par interpolation sur grille $10\times$ plus fine : $R(\tilde{x}) = y''_{\text{interp}} + f(y_{\text{interp}})$.
Entre les nœuds, le résidu est uniformément petit : de l'ordre de $10^{-12}$ à $10^{-14}$.
**C'est la preuve** que le polynôme de Tchebychev satisfait l'équation différentielle **partout** dans le domaine.

---

### PARTIE 3 : RÉSULTATS ET INTERPRÉTATIONS (Slides 5-6)

---

### [Slide 5] Équation de Bratu et comparaison FD

**Équation de Bratu (Figures G, H, I, J) :**

Pour $\lambda = 0,8$ (Figure G) : solution symétrique, $y_{\max}=0,7465$, convergence en 7 itérations, résidu $6,23\times10^{-15}$.

**Branche secondaire (Figures H et I) :** $\lambda_c \approx 0,869$, $y_{\max} \approx 1,02$. Pour $\lambda \approx 0,8257$, convergence en 14 itérations.

**Convergence spectrale (Figure J) :** décroissance exponentielle $e^{-\alpha N}$ : 14 points → $10^{-8}$, 20 points → $10^{-15}$.

**Comparaison Chebyshev vs FD (Figure K) :**
- $N=19$ : Chebyshev $10^{-9}$ vs FD $2\times10^{-3}$
- **Gain : $10^6$ fois plus précis !**
- FD nécessiterait $>1000$ points pour la même précision.

**Bilan des performances :**

| Problème | Itérations | Erreur $L^\infty$ | $N_{\text{opt}}$ |
|----------|------------|-------------------|------------------|
| Linéaire | 1 | $10^{-14}$ | 15 |
| Quadratique | 5 | $10^{-15}$ | 15 |
| Bratu $\lambda=0,8$ | 7 | $10^{-14}$ | 20 |
| Bratu $\lambda=0,8257$ | 14 | $10^{-14}$ | 25 |

---

### [Slide 6] Interprétations : CStat et test du bruit blanc

**Analyse statistique de l'erreur résiduelle (CStat) :**

Pour obtenir une validation rigoureuse, nous analysons la **structure de l'erreur résiduelle**. Une erreur résiduelle **optimale** possède les propriétés suivantes :

- Elle est **non biaisée** (moyenne nulle)
- Elle ne présente **aucune structure déterministe**
- Elle suit une **loi normale centrée réduite**

**Test du bruit blanc (BBl) :**

C'est exactement ce que nous observons pour la méthode Chebyshev :
- Distribution normale (courbe en cloche sur l'histogramme)
- Absence d'oscillations régulières
- Le résidu résiduel est un **bruit blanc**

**Interprétation :**
- Si une erreur résiduelle présentait une structure déterministe (forme en cloche régulière, oscillations), cela indiquerait un **biais** dans le choix de la base ou un **défaut de convergence** de Newton — une quantité physique resterait non capturée.
- Notre solveur est donc **optimal** : toute la « physique » a été extraite, l'erreur résiduelle n'est que du bruit d'arrondi numérique.

**Résumé des contributions :**
- Convergence **exponentielle** : $N=20$ suffit
- Convergence **quadratique** : 5–15 itérations
- Précision **machine** : $10^{-15}$
- **CQS** : résidu inter-nœuds uniforme $10^{-12}$–$10^{-14}$
- **CStat + BBl** : erreur non biaisée, distribution normale, bruit blanc

**Perspectives :**
1. Continuation paramétrique pour les bifurcations
2. Systèmes d'EDO non linéaires
3. Extension aux EDP (2D/3D)
4. Optimisation Fortran/C++

---

**Merci de votre attention. Je réponds maintenant à vos questions.**

---

## Récapitulatif des 6 slides

| Slide | Partie | Contenu |
|-------|--------|---------|
| 1 | Théorie | Collocation Tchebychev + matrices |
| 2 | Théorie | Newton-Kantorovich + métrique $L^\infty$ |
| 3 | Pratique | Implémentation + cas tests + Jacobiens |
| 4 | Pratique | Résultats (linéaire, quadratique) + **CQS** |
| 5 | Résultats | Bratu + comparaison FD + tableau |
| 6 | Interprétations | **CStat** + **BBl** (bruit blanc) + perspectives |

**Durée estimée :** environ 1 minute par slide → 6 minutes.




Russe
## ДИСКУРС ЗАЩИТЫ (6 минут, 6 слайдов)

**Структура:**
- **Слайды 1-2: Теория** (метод, Ньютон-Канторович, метрики)
- **Слайды 3-4: Практика** (реализация, тесты)
- **Слайды 5-6: Результаты и интерпретации** (графики, CQS, CStat, BBl)

---

### ЧАСТЬ 1: ТЕОРИЯ (Слайды 1-2)

---

### [Слайд 1] Введение и метод коллокации

Уважаемый председатель, уважаемые члены комиссии,

Я представляю свою работу по **решению обыкновенных дифференциальных уравнений второго порядка методом спектральной коллокации Чебышева**.

**Общая задача:**
$$y''(x) = \mathcal{F}(x, y, y'), \quad x \in [-1,1], \qquad y(-1)=\alpha,\; y(1)=\beta$$

**Полиномы Чебышева:** $T_n(x) = \cos(n \arccos x)$

**Свойство минимакса:** они устраняют феномен Рунге.

**Узлы Гаусса-Лобатто:** $x_j = \cos(\pi j / N)$ — сгущение к краям.

**Матрица дифференцирования $D$:**
$$D_{ij} = \frac{c_i}{c_j}\frac{(-1)^{i+j}}{x_i-x_j}\;(i\neq j), \qquad D_{ii} = -\sum_{j\neq i} D_{ij}$$

Таким образом: $\mathbf{y}' = D\mathbf{y}$, $\mathbf{y}'' = D^2\mathbf{y}$.

Нелинейные члены $\mathcal{F}(x,y,y')$ вычисляются **точечно** в узлах — никаких сложных интегралов.

---

### [Слайд 2] Метод Ньютона-Канторовича и метрики ошибки

**Метод Ньютона-Канторовича:**

Дискретизированная задача: $\mathbf{F}(\mathbf{y}) = D^2\mathbf{y} - \mathcal{F}(\mathbf{x}, \mathbf{y}, D\mathbf{y}) = \mathbf{0}$

Итерация: $\mathcal{J}(\mathbf{y}^{(k)}) \cdot \delta\mathbf{y}^{(k)} = -\mathbf{F}(\mathbf{y}^{(k)})$, $\mathbf{y}^{(k+1)} = \mathbf{y}^{(k)} + \delta\mathbf{y}^{(k)}$

Якобиан: $\mathcal{J} = D^2 - \text{diag}(\partial\mathcal{F}/\partial y) - \text{diag}(\partial\mathcal{F}/\partial y')\cdot D$

**Квадратичная сходимость:** 5–15 итераций до $10^{-14}$.

**Граничные условия (Дирихле):** Техника «Bordering» — замена строк.

**Метрика ошибки $L^\infty$:**
$$\|\epsilon\|_\infty = \max_{0 \leq j \leq N} |y_{\text{num}}(x_j) - y_{\text{ref}}(x_j)|$$

Эта метрика гарантирует, что **ни одна точка** в области не отклоняется за пределы заданного допуска.

---

### ЧАСТЬ 2: ПРАКТИКА (Слайды 3-4)

---

### [Слайд 3] Программная реализация

**Программный стек Python:**
- **NumPy** : матрицы $D$, $D^2$, векторизованные операции
- **SciPy** : решатели СЛАУ, интерполяции
- **Matplotlib** : визуализация

**Архитектура решателя:**
1. Построение $D$ и $D^2$ (формулы Трефетена)
2. Цикл Ньютона: $\mathcal{J}\,\delta\mathbf{y} = -\mathbf{F}(\mathbf{y})$
3. Bordering для граничных условий
4. Критерий остановки: $\|\delta\mathbf{y}\|_\infty < 10^{-14}$

**Тестовые случаи:**
- Линейный: $y'' + y = 0$, $y(1)=1$, $y(-1)=0$
- Квадратичный: $y'' - y^2 = -(x^4+2)$, $y(\pm1)=0$, точное решение $y=-x^2$
- Брату: $y'' + \lambda e^y = 0$, $y(\pm1)=0$ (экспоненциальная нелинейность)

**Якобианы:**

| Уравнение | $\mathcal{F}$ | Якобиан |
|-----------|---------------|---------|
| Линейное | $-y$ | $D^2 + I$ |
| Квадратичное | $y^2 + (x^4+2)$ | $D^2 - 2\,\text{diag}(y)$ |
| Брату | $-\lambda e^y$ | $D^2 + \lambda\,\text{diag}(e^y)$ |

---

### [Слайд 4] Результаты: сходимость и невязки

**Линейный случай (Рисунки A, B, C):**
- $N=15$ точек → ошибка $10^{-14}$ (машинная точность)
- Экспоненциальная сходимость (Рисунок B): Чебышев vs РК → разрыв $10^{10}$!
- Межузловые невязки (Рисунок C): Чебышев → $10^{-14}$ (шум), РК → $10^{-2}$ (осцилляции)

**Квадратичный случай (Рисунки D, E, F):**
- Ньютон сходится за **5 итераций** до $6,99\times10^{-15}$
- Спектральная сходимость сохраняется (Рисунок E)
- Невязки идентичны линейному случаю (Рисунок F)

**CQS - Сертификат качества спектральной сходимости (межузловой):**

Проверка путем интерполяции на сетке в $10$ раз более мелкой: $R(\tilde{x}) = y''_{\text{interp}} + f(y_{\text{interp}})$.

Между узлами невязка равномерно мала: порядка $10^{-12}$ до $10^{-14}$.

**Это доказательство** того, что полином Чебышева удовлетворяет дифференциальному уравнению **везде** в области.

---

### ЧАСТЬ 3: РЕЗУЛЬТАТЫ И ИНТЕРПРЕТАЦИИ (Слайды 5-6)

---

### [Слайд 5] Уравнение Брату и сравнение с РК

**Уравнение Брату (Рисунки G, H, I, J):**

Для $\lambda = 0,8$ (Рисунок G): симметричное решение, $y_{\max}=0,7465$, сходимость за 7 итераций, невязка $6,23\times10^{-15}$.

**Вторичная ветвь (Рисунки H и I):** $\lambda_c \approx 0,869$, $y_{\max} \approx 1,02$. Для $\lambda \approx 0,8257$ сходимость за 14 итераций.

**Спектральная сходимость (Рисунок J):** экспоненциальное убывание $e^{-\alpha N}$: 14 точек → $10^{-8}$, 20 точек → $10^{-15}$.

**Сравнение Чебышев vs РК (Рисунок K):**
- $N=19$: Чебышев $10^{-9}$ vs РК $2\times10^{-3}$
- **Выигрыш: в $10^6$ раз точнее!**
- РК потребовалось бы $>1000$ точек для той же точности.

**Сводка производительности:**

| Задача | Итерации | Ошибка $L^\infty$ | $N_{\text{opt}}$ |
|--------|----------|-------------------|------------------|
| Линейная | 1 | $10^{-14}$ | 15 |
| Квадратичная | 5 | $10^{-15}$ | 15 |
| Брату $\lambda=0,8$ | 7 | $10^{-14}$ | 20 |
| Брату $\lambda=0,8257$ | 14 | $10^{-14}$ | 25 |

---

### [Слайд 6] Интерпретации: CStat и тест белого шума

**Статистический анализ остаточной ошибки (CStat):**

Для получения строгой валидации мы анализируем **структуру остаточной ошибки**. Оптимальная остаточная ошибка обладает следующими свойствами:

- Она **несмещенная** (среднее равно нулю)
- У нее нет **детерминированной структуры**
- Она следует **стандартному нормальному распределению**

**Тест белого шума (BBl):**

Именно это мы наблюдаем для метода Чебышева:
- Нормальное распределение (колоколообразная кривая на гистограмме)
- Отсутствие регулярных осцилляций
- Остаточная невязка представляет собой **белый шум**

**Интерпретация:**
- Если бы остаточная ошибка имела детерминированную структуру (регулярную колоколообразную форму, осцилляции), это указывало бы на **смещение** в выборе базиса или **отсутствие сходимости** Ньютона — некоторая физическая величина осталась бы неучтенной в ошибке.
- Наш решатель **оптимален**: вся «физика» извлечена, остаточная ошибка — лишь численный шум округления.

**Резюме вкладов:**
- **Экспоненциальная** сходимость: $N=20$ достаточно
- **Квадратичная** сходимость: 5–15 итераций
- **Машинная** точность: $10^{-15}$
- **CQS**: межузловая невязка равномерна $10^{-12}$–$10^{-14}$
- **CStat + BBl**: несмещенная ошибка, нормальное распределение, белый шум

**Перспективы:**
1. Параметрическое продолжение для бифуркаций
2. Системы нелинейных ОДУ
3. Расширение на УЧП (2D/3D)
4. Оптимизация Fortran/C++

---

**Спасибо за внимание. Я готов ответить на ваши вопросы.**

---

## Резюме 6 слайдов

| Слайд | Часть | Содержание |
|-------|-------|------------|
| 1 | Теория | Коллокация Чебышева + матрицы |
| 2 | Теория | Ньютон-Канторович + метрика $L^\infty$ |
| 3 | Практика | Реализация + тесты + якобианы |
| 4 | Практика | Результаты (линейный, квадратичный) + **CQS** |
| 5 | Результаты | Брату + сравнение с РК + таблица |
| 6 | Интерпретации | **CStat** + **BBl** (белый шум) + перспективы |

**Оценка времени:** примерно 1 минута на слайд → 6 минут.