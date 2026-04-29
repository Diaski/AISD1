import random

# Parametry testu
N_SEQUENTIAL = 100000  # Zniszczy zwykłe BST
N_CHAOS = 200000       # Przetestuje wycieki pamięci (malloc/free)
TOTAL_N = N_SEQUENTIAL + N_CHAOS

with open("hardcore_test.txt", "w") as f:
    f.write(f"{TOTAL_N}\n")
    
    # FAZA 1: Dodawanie posortowanych ID (test balansu drzewa)
    print("Generowanie fazy sekwencyjnej...")
    for i in range(1, N_SEQUENTIAL + 1):
        f.write(f"A {i} {random.randint(10, 1000)}\n")
        
    # FAZA 2: Całkowity chaos (test pamięci i aktualizacji)
    print("Generowanie fazy chaosu (dodawanie, usuwanie, aktualizacje)...")
    for _ in range(N_CHAOS):
        op = random.choices(['A', 'D', 'S', 'C'], weights=[40, 30, 20, 10])[0]
        
        if op == 'A':
            # Często nadpisujemy istniejące ID, żeby wymusić zwalnianie starego węzła
            key = random.randint(1, N_SEQUENTIAL // 2) 
            price = random.randint(1, 10000)
            f.write(f"A {key} {price}\n")
            
        elif op == 'D':
            # Usuwamy losowe węzły, żeby pofragmentować pamięć
            key = random.randint(1, N_SEQUENTIAL)
            f.write(f"D {key}\n")
            
        elif op == 'S':
            # Sumowanie dużych przedziałów
            id_min = random.randint(1, N_SEQUENTIAL // 2)
            id_max = id_min + random.randint(100, 50000)
            f.write(f"S {id_min} {id_max}\n")
            
        elif op == 'C':
            f.write("C\n")

print("Zrobione! Plik hardcore_test.txt jest gotowy.")