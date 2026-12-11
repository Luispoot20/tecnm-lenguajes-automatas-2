import re
import subprocess
from pathlib import Path

RAIZ = Path(__file__).resolve().parent
BIN = RAIZ.parent.parent / "lenguajito"

total = 0
correctas = 0

for archivo in sorted(RAIZ.glob("*.lj")):
    total += 1
    esperado = archivo.with_suffix(".err").read_text().split()
    linea, codigo = esperado

    resultado = subprocess.run(
        [str(BIN), str(archivo), "--run"],
        capture_output=True,
        text=True
    )

    salida = resultado.stdout + resultado.stderr
    patron = rf":{linea}:\d+: error {codigo}:"

    if resultado.returncode == 1 and re.search(patron, salida):
        print(f"OK: {archivo.name} - {codigo}")
        correctas += 1
    else:
        print(f"ERROR: {archivo.name}")
        print(salida)

print(f"\nPruebas propias: {correctas}/{total}")
