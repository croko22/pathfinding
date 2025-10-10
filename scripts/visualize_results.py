import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as mticker
import os

# La ruta ahora sube un nivel (../) para encontrar la carpeta 'output'
CSV_PATH = 'output/benchmark_results.csv'

def format_cells(x, pos):
    """Formatea números grandes del eje X a K (miles) o M (millones)."""
    if x >= 1e6:
        return f'{int(x/1e6)}M'
    if x >= 1e3:
        return f'{int(x/1e3)}K'
    return str(int(x))

def plot_benchmark_results(csv_path=CSV_PATH):
    """
    Carga los resultados del benchmark y genera dos gráficos: uno para el tiempo
    de ejecución y otro para el costo del camino.
    """
    if not os.path.exists(csv_path):
        print(f"Error: El archivo '{csv_path}' no fue encontrado.")
        print("Solución: Ejecuta el benchmark de C++ para generar el archivo ('./run.sh run benchmark').")
        return

    # Verificación para evitar el 'EmptyDataError'
    if os.path.getsize(csv_path) == 0:
        print(f"Error: El archivo '{csv_path}' está vacío.")
        print("Solución: El benchmark de C++ no generó datos. Vuelve a ejecutarlo.")
        return

    try:
        df = pd.read_csv(csv_path)
    except pd.errors.EmptyDataError:
        print(f"Error: El archivo '{csv_path}' parece estar vacío o malformado.")
        return


    # --- Gráfico 1: Tiempo de Ejecución ---
    fig_time, ax_time = plt.subplots(figsize=(12, 7))
    
    ax_time.plot(df['cells'], df['a_star_avg_s'], marker='o', linestyle='-', label='A*')
    ax_time.plot(df['cells'], df['dijkstra_avg_s'], marker='s', linestyle='--', label='Dijkstra')
    ax_time.plot(df['cells'], df['d_star_lite_avg_s'], marker='^', linestyle=':', label='D* Lite')

    ax_time.set_title('Rendimiento: Tiempo de Ejecución vs. Tamaño de la Grilla', fontsize=16, fontweight='bold')
    ax_time.set_xlabel('Número Total de Celdas en la Grilla', fontsize=12)
    ax_time.set_ylabel('Tiempo Promedio (segundos, escala logarítmica)', fontsize=12)
    ax_time.set_yscale('log') # Escala logarítmica para ver mejor las diferencias
    ax_time.get_xaxis().set_major_formatter(mticker.FuncFormatter(format_cells))
    ax_time.legend(title='Algoritmo')
    ax_time.grid(True, which='both', linestyle='--', linewidth=0.5)
    
    plt.tight_layout()
    time_plot_filename = 'output/benchmark_time_plot.png'
    plt.savefig(time_plot_filename)
    print(f"Gráfico de tiempo guardado como '{time_plot_filename}'")
    
    # --- Gráfico 2: Costo del Camino ---
    fig_cost, ax_cost = plt.subplots(figsize=(12, 7))

    ax_cost.plot(df['cells'], df['a_star_avg_cost'], marker='o', linestyle='-', label='A*')
    ax_cost.plot(df['cells'], df['dijkstra_avg_cost'], marker='s', linestyle='--', label='Dijkstra')

    ax_cost.set_title('Calidad del Camino: Costo Promedio vs. Tamaño de la Grilla', fontsize=16, fontweight='bold')
    ax_cost.set_xlabel('Número Total de Celdas en la Grilla', fontsize=12)
    ax_cost.set_ylabel('Costo Promedio del Camino', fontsize=12)
    ax_cost.get_xaxis().set_major_formatter(mticker.FuncFormatter(format_cells))
    ax_cost.legend(title='Algoritmo')
    ax_cost.grid(True, which='both', linestyle='--', linewidth=0.5)

    # Añadir texto explicativo al gráfico de costos
    ax_cost.text(0.5, 0.5, 'Costos idénticos confirman\nque A* (con heurística admisible)\nencuentra el mismo camino\nóptimo que Dijkstra',
                 horizontalalignment='center', verticalalignment='center',
                 transform=ax_cost.transAxes, fontsize=12, style='italic',
                 bbox=dict(boxstyle='round,pad=0.5', fc='wheat', alpha=0.5))

    plt.tight_layout()
    cost_plot_filename = 'output/benchmark_cost_plot.png'
    plt.savefig(cost_plot_filename)
    print(f"Gráfico de costo guardado como '{cost_plot_filename}'")

    print("\nVisualización completada. Cierra la ventana del gráfico para terminar.")
    plt.show()

if __name__ == '__main__':
    plot_benchmark_results()

