import random
import os

# -----------------------------
# CONFIGURATION
# -----------------------------


#normal forms are:
#1 Invariance G(φ)
#2 Stabilization FG(φ)
#3 Strict ordering φ U_I ψ
#4 Sequenced visit pattern F_I1 (φn ∧ FI_x (φ_… ∧ FI_xx (φ2 ∧ FI (φ_1 ))))
#5 Sequenced visit + stabilization FI ((φ2) ∧ FI_x (FI_y (φ)))
#6 Reach regions in any order FI (φ9) ∧ . . . ∧ FI (φ0)
NORMAL_FORMS = [6]          # choose normal forms to generate, e.g. [1,3] selects types 1 and 3

NUM_FORMULAS = 100 # 20
NUM_VARIABLES = 30
MAX_TIME = 50 # 10
MAX_VALUE = 20 #for the comparisons
NEGATION_PROB = 0.0

# VARIABLES = [chr(ord('a') + i) for i in range(NUM_VARIABLES)]
VARIABLES = ['a' + str(i) for i in range(NUM_VARIABLES)]

COMPARISONS = ["<", "<=", "=", ">=", ">"]
# LOGICAL = ["&&", "||"]
LOGICAL = ["&&"]


# -----------------------------
# BASIC GENERATORS
# -----------------------------

def random_interval():
    a = random.randint(0, MAX_TIME - 1)
    b = random.randint(a + 1, MAX_TIME)
    return f"[{a},{b}]"


def random_value():
    return random.randint(-MAX_VALUE, MAX_VALUE)


def random_variable():
    return random.choice(VARIABLES)


def random_comparison():
    return random.choice(COMPARISONS)


def atomic_formula():
    """Generate atomic predicate like (a < 3)"""
    v = random_variable()
    op = random_comparison()
    val = random_value()
    return f"({v}{op}{val})"


def logical_formula():
    # decide whether to combine two atoms or not
    if random.random() < 0.5:
        return atomic_formula()

    left = atomic_formula()
    right = atomic_formula()
    op = random.choice(LOGICAL)

    return f"({left} {op} {right})"


def maybe_negate(formula):
    if random.random() < NEGATION_PROB:
        return f"!({formula})"
    return formula


# -----------------------------
# NORMAL FORMS
# -----------------------------

def invariance():
    """□(φ) -> <G>[a,b] φ"""
    interval = random_interval()
    phi = logical_formula()
    return f"<G>{interval} {phi}"


def stabilization():
    """◇□(φ) -> <F>[a,b] <G>[c,d] φ"""
    i1 = random_interval()
    i2 = random_interval()
    phi = logical_formula()
    return f"<F>{i1} (<G>{i2} {phi})"


def strict_ordering():
    """φ U_I ψ"""
    interval = random_interval()
    phi = logical_formula()
    psi = logical_formula()
    return f"({phi}) <U>{interval} ({psi})"


def sequenced_visit():
    """Nested eventually pattern"""
    depth = random.randint(2, 4)

    formula = atomic_formula()

    for _ in range(depth):
        interval = random_interval()
        next_phi = atomic_formula()
        formula = f"{next_phi} && <F>{interval} ({formula})"

    interval = random_interval()
    return f"<F>{interval} ({formula})"


def sequenced_visit_stabilization():
    """◇(φ ∧ ◇□ψ)"""
    i1 = random_interval()
    i2 = random_interval()

    phi = atomic_formula()
    psi = atomic_formula()

    return f"<F>{i1} ({phi} && <F>{i2} (<G>{random_interval()} {psi}))"


def reach_any_order():
    """◇φ1 ∧ ◇φ2 ∧ ..."""
    regions = random.randint(2, 5)

    parts = []
    for _ in range(regions):
        interval = random_interval()
        parts.append(f"<F>{interval} {atomic_formula()}")

    return " && ".join(parts)


NORMAL_FORM_FUNCTIONS = {
    1: invariance,
    2: stabilization,
    3: strict_ordering,
    4: sequenced_visit,
    5: sequenced_visit_stabilization,
    6: reach_any_order,
}


# -----------------------------
# MAIN GENERATOR
# -----------------------------

def generate_formula():
    form = random.choice(NORMAL_FORMS)
    formula = NORMAL_FORM_FUNCTIONS[form]()
    return maybe_negate(formula)
    
def generate_nf_formula(form):
    formula = NORMAL_FORM_FUNCTIONS[form]()
    return maybe_negate(formula)


def generate_formulas():
    return [generate_formula() for _ in range(NUM_FORMULAS)]
    
# generate exactly one KB where each formula corresponds to a given normal form
# nf: normal form
# num_formulas: number of formulas
def generate_benchmark_KBs(nf, num_formulas):
    return [generate_nf_formula(nf) for _ in range(num_formulas)]

# -----------------------------
# RUN
# -----------------------------

if __name__ == "__main__":

    nfs = [1,2,3,4,5,6]
    max_times = [3,5,10,25,100]
    num_formulas_range = [3,5,10,15,30,50]
    save_path = "benchmarks/"
    
    for nf in nfs:
        for max_time in max_times:
            MAX_TIME = max_time
            
            for num_formulas in num_formulas_range:
                file_name = "nf" + str(nf) + "_m" + str(max_time) + "_f" + str(num_formulas) + ".txt"
                print(file_name)
                file_path = os.path.join(save_path, file_name)
                
                # set NUM_VARIABLES depending on the number of formulas:
                num_vars = round(num_formulas * random.randint(10,40) * 0.01)
                if num_vars < 2:
                    num_vars = 2
                elif num_vars > 20:
                    num_vars = 20
                NUM_VARIABLES = num_vars
                VARIABLES = ['a' + str(i) for i in range(NUM_VARIABLES)]
                print("number of variables", num_vars)
                
                
                # set MAX_VALUE:
                max_val = round(max_time * random.randint(50,80) * 0.01)
                if max_val < 1:
                    max_val = 1
                elif max_val > 15:
                    max_val = 15
                MAX_VALUE = max_val
                print("max val", max_val)
                          
                formulas = generate_benchmark_KBs(nf, num_formulas)
                
                out_file = open(file_path, 'a+')
                for f in formulas:
                    out_file.write(f + "\n")
                    
                out_file.close()

