import javax.swing.*;
import java.awt.*;

public class Tarea3 extends JFrame {
    // Tarea realizada por: Ulises Alvarez Moreno - Matrícula: 333008899 - Fecha: 09/10/2024
    private JLabel areaTexto;
    private JButton btnFrase1, btnFrase2, btnFrase3;
    private JButton btnRojo, btnAzul, btnVerde;
    private JButton btnIzquierda, btnCentro, btnDerecha;
    private JButton btnLimpiar, btnSalir;

    public Tarea3() {
        setTitle("Aplicación de 11 Botones");
        setSize(600, 400);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);
        setLayout(new BorderLayout());

        // Área de texto central
        areaTexto = new JLabel("Texto de ejemplo...", SwingConstants.CENTER);
        areaTexto.setFont(new Font("Arial", Font.PLAIN, 16));
        areaTexto.setOpaque(true);
        areaTexto.setBackground(Color.WHITE);
        areaTexto.setBorder(BorderFactory.createEmptyBorder(20, 20, 20, 20));
        add(areaTexto, BorderLayout.CENTER);

        // Panel de botones
        JPanel panelBotones = new JPanel(new GridLayout(3, 4, 5, 5));
        panelBotones.setBorder(BorderFactory.createEmptyBorder(10, 10, 10, 10));

        // Fila 1: Frases
        btnFrase1 = new JButton("Frase 1");
        btnFrase2 = new JButton("Frase 2");
        btnFrase3 = new JButton("Frase 3");

        // Fila 2: Colores
        btnRojo = new JButton("Texto Rojo");
        btnAzul = new JButton("Texto Azul");
        btnVerde = new JButton("Texto Verde");

        // Fila 3: Alineación
        btnIzquierda = new JButton("Alinear Izquierda");
        btnCentro = new JButton("Alinear Centro");
        btnDerecha = new JButton("Alinear Derecha");

        // Fila 4: Control
        btnLimpiar = new JButton("Limpiar");
        btnSalir = new JButton("Salir");
        JButton espacioVacio = new JButton();
        espacioVacio.setEnabled(false);

        // Agregar al panel
        panelBotones.add(btnFrase1);
        panelBotones.add(btnFrase2);
        panelBotones.add(btnFrase3);
        panelBotones.add(btnRojo);
        panelBotones.add(btnAzul);
        panelBotones.add(btnVerde);
        panelBotones.add(btnIzquierda);
        panelBotones.add(btnCentro);
        panelBotones.add(btnDerecha);
        panelBotones.add(btnLimpiar);
        panelBotones.add(btnSalir);
        panelBotones.add(espacioVacio);

        add(panelBotones, BorderLayout.SOUTH);

        // Lógica de Eventos
        btnFrase1.addActionListener(e -> {
            areaTexto.setText("¡Hola! Esta es la primera frase.");
            areaTexto.setHorizontalAlignment(SwingConstants.CENTER);
        });

        btnFrase2.addActionListener(e -> {
            areaTexto.setText("Aprender Java es muy divertido.");
            areaTexto.setHorizontalAlignment(SwingConstants.CENTER);
        });

        btnFrase3.addActionListener(e -> {
            areaTexto.setText("Programar requiere práctica constante.");
            areaTexto.setHorizontalAlignment(SwingConstants.CENTER);
        });

        btnRojo.addActionListener(e -> areaTexto.setForeground(Color.RED));
        btnAzul.addActionListener(e -> areaTexto.setForeground(Color.BLUE));
        btnVerde.addActionListener(e -> areaTexto.setForeground(new Color(0, 150, 0)));

        btnIzquierda.addActionListener(e -> areaTexto.setHorizontalAlignment(SwingConstants.LEFT));
        btnCentro.addActionListener(e -> areaTexto.setHorizontalAlignment(SwingConstants.CENTER));
        btnDerecha.addActionListener(e -> areaTexto.setHorizontalAlignment(SwingConstants.RIGHT));

        btnLimpiar.addActionListener(e -> areaTexto.setText(""));
        btnSalir.addActionListener(e -> System.exit(0));
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> new Tarea3().setVisible(true));
    }
}