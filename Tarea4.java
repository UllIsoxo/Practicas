import javax.swing.*;
import java.awt.*;

public class Tarea4 extends JFrame {
    // Autor: ALvarez MOreno Ulises - Matrícula: 333008899 - Fecha: 23/10/2026
    private static final long serialVersionUID = 1L;

    private final int[] preciosDama = {600, 1000, 850, 750, 900};
    private final int[][] preciosCaballero = {
        {800, 950, 1100},
        {700, 850, 1000}
    };
    private final int[][][] preciosNino = {
        {{400, 500}, {550, 600}},
        {{650, 700}, {750, 800}}
    };

    private final String[] modelosDama = {
        "Tacones", "Tenis", "Botas", "Sandalias", "Zapatillas"
    };
    private final String[][] modelosCaballero = {
        {"Tenis", "Botas", "Zapatos"},
        {"Sandalias", "Mocasines", "Zapatillas"}
    };
    private final String[][][] modelosNino = {
        {{"Tenis", "Botas"}, {"Zapatos", "Sandalias"}},
        {{"Zapatillas", "Mocasines"}, {"Botines", "Escolares"}}
    };

    private final JComboBox<String> cmbTipo = new JComboBox<>(
        new String[]{"Dama", "Caballero", "Niño"}
    );
    private final JPanel panelModelos = new JPanel(new GridLayout(0, 2, 8, 8));
    private final JCheckBox chkMembresia = new JCheckBox("Aplicar descuento de membresía (10%)");
    private final JLabel lblResultado = new JLabel("Selecciona uno o más modelos.");
    private JCheckBox[] checksModelos = new JCheckBox[0];
    private int[] preciosOpciones = new int[0];

    public Tarea4() {
        setTitle("Tienda de calzado");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(540, 460);
        setMinimumSize(new Dimension(480, 400));
        setLocationRelativeTo(null);
        setLayout(new BorderLayout(12, 12));

        JLabel titulo = new JLabel("Selección de calzado", SwingConstants.CENTER);
        titulo.setFont(new Font("Arial", Font.BOLD, 22));
        titulo.setBorder(BorderFactory.createEmptyBorder(15, 10, 0, 10));
        add(titulo, BorderLayout.NORTH);

        JPanel panelPrincipal = new JPanel(new BorderLayout(8, 8));
        panelPrincipal.setBorder(BorderFactory.createEmptyBorder(0, 18, 15, 18));

        JPanel panelTipo = new JPanel(new FlowLayout(FlowLayout.LEFT));
        panelTipo.add(new JLabel("Tipo de calzado:"));
        panelTipo.add(cmbTipo);

        JLabel lblModelos = new JLabel("Modelos disponibles (precios de ejemplo en MXN):");
        JPanel panelSeleccion = new JPanel(new BorderLayout(5, 8));
        panelSeleccion.add(lblModelos, BorderLayout.NORTH);
        panelSeleccion.add(panelModelos, BorderLayout.CENTER);

        JPanel panelInferior = new JPanel(new GridLayout(0, 1, 5, 5));
        panelInferior.add(chkMembresia);
        lblResultado.setFont(new Font("Arial", Font.BOLD, 15));
        panelInferior.add(lblResultado);

        JPanel panelBotones = new JPanel(new FlowLayout(FlowLayout.RIGHT));
        JButton btnCalcular = new JButton("Calcular total");
        JButton btnLimpiar = new JButton("Limpiar");
        panelBotones.add(btnLimpiar);
        panelBotones.add(btnCalcular);
        panelInferior.add(panelBotones);

        panelPrincipal.add(panelTipo, BorderLayout.NORTH);
        panelPrincipal.add(panelSeleccion, BorderLayout.CENTER);
        panelPrincipal.add(panelInferior, BorderLayout.SOUTH);
        add(panelPrincipal, BorderLayout.CENTER);

        cmbTipo.addActionListener(e -> actualizarModelos());
        btnCalcular.addActionListener(e -> calcularTotal());
        btnLimpiar.addActionListener(e -> limpiarSeleccion());
        actualizarModelos();
    }

    private void actualizarModelos() {
        panelModelos.removeAll();
        int tipo = cmbTipo.getSelectedIndex();

        if (tipo == 0) {
            checksModelos = new JCheckBox[modelosDama.length];
            preciosOpciones = preciosDama.clone();
            for (int i = 0; i < modelosDama.length; i++) {
                checksModelos[i] = crearOpcion(modelosDama[i], preciosOpciones[i]);
            }
        } else if (tipo == 1) {
            int cantidad = contarModelosCaballero();
            checksModelos = new JCheckBox[cantidad];
            preciosOpciones = new int[cantidad];
            int indice = 0;
            for (int fila = 0; fila < modelosCaballero.length; fila++) {
                for (int columna = 0; columna < modelosCaballero[fila].length; columna++) {
                    checksModelos[indice] = crearOpcion(
                        modelosCaballero[fila][columna],
                        preciosCaballero[fila][columna]
                    );
                    preciosOpciones[indice] = preciosCaballero[fila][columna];
                    indice++;
                }
            }
        } else {
            int cantidad = contarModelosNino();
            checksModelos = new JCheckBox[cantidad];
            preciosOpciones = new int[cantidad];
            int indice = 0;
            for (int grupo = 0; grupo < modelosNino.length; grupo++) {
                for (int fila = 0; fila < modelosNino[grupo].length; fila++) {
                    for (int columna = 0; columna < modelosNino[grupo][fila].length; columna++) {
                        checksModelos[indice] = crearOpcion(
                            modelosNino[grupo][fila][columna],
                            preciosNino[grupo][fila][columna]
                        );
                        preciosOpciones[indice] = preciosNino[grupo][fila][columna];
                        indice++;
                    }
                }
            }
        }

        for (JCheckBox check : checksModelos) {
            panelModelos.add(check);
        }
        lblResultado.setText("Selecciona uno o más modelos.");
        panelModelos.revalidate();
        panelModelos.repaint();
    }

    private JCheckBox crearOpcion(String modelo, int precio) {
        return new JCheckBox(modelo + " - $" + precio);
    }

    private int contarModelosCaballero() {
        int cantidad = 0;
        for (String[] fila : modelosCaballero) {
            cantidad += fila.length;
        }
        return cantidad;
    }

    private int contarModelosNino() {
        int cantidad = 0;
        for (String[][] grupo : modelosNino) {
            for (String[] fila : grupo) {
                cantidad += fila.length;
            }
        }
        return cantidad;
    }

    private void calcularTotal() {
        int subtotal = 0;
        int seleccionados = 0;

        for (int i = 0; i < checksModelos.length; i++) {
            if (checksModelos[i].isSelected()) {
                subtotal += preciosOpciones[i];
                seleccionados++;
            }
        }

        if (seleccionados == 0) {
            JOptionPane.showMessageDialog(
                this,
                "Selecciona al menos un modelo.",
                "Sin selección",
                JOptionPane.WARNING_MESSAGE
            );
            return;
        }

        double descuento = chkMembresia.isSelected() ? subtotal * 0.10 : 0;
        double total = subtotal - descuento;
        lblResultado.setText(String.format(
            "Subtotal: $%d | Descuento: $%.2f | Total: $%.2f MXN",
            subtotal,
            descuento,
            total
        ));
    }

    private void limpiarSeleccion() {
        for (JCheckBox check : checksModelos) {
            check.setSelected(false);
        }
        chkMembresia.setSelected(false);
        lblResultado.setText("Selecciona uno o más modelos.");
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> new Tarea4().setVisible(true));
    }
}
