import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class Tarea2 extends JFrame {
    // Tarea realizada por: Ulises Alvarez Moreno - Matrícula: 333008899 - Fecha: 09/10/2024
    private JTextField txtNum1, txtNum2, txtResultado;
    private JButton btnSuma, btnResta, btnMulti, btnDiv, btnPot, btnRaiz, btnLimpiar, btnSalir;

    public Tarea2() {
        setTitle("Calculadora Básica");
        setSize(400, 300);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);
        setLayout(new BorderLayout(10, 10));

        // Panel de entradas
        JPanel panelEntradas = new JPanel(new GridLayout(3, 2, 5, 5));
        panelEntradas.setBorder(BorderFactory.createEmptyBorder(10, 10, 10, 10));
        
        panelEntradas.add(new JLabel("Número 1:"));
        txtNum1 = new JTextField();
        panelEntradas.add(txtNum1);

        panelEntradas.add(new JLabel("Número 2:"));
        txtNum2 = new JTextField();
        panelEntradas.add(txtNum2);

        panelEntradas.add(new JLabel("Resultado:"));
        txtResultado = new JTextField();
        txtResultado.setEditable(false);
        panelEntradas.add(txtResultado);

        add(panelEntradas, BorderLayout.NORTH);

        // Panel de botones de operaciones
        JPanel panelOperaciones = new JPanel(new GridLayout(2, 3, 5, 5));
        panelOperaciones.setBorder(BorderFactory.createEmptyBorder(0, 10, 10, 10));
        
        btnSuma = new JButton("Suma");
        btnResta = new JButton("Resta");
        btnMulti = new JButton("Multiplicación");
        btnDiv = new JButton("División");
        btnPot = new JButton("Potencia");
        btnRaiz = new JButton("Raíz Cuadrada (N1)");

        panelOperaciones.add(btnSuma);
        panelOperaciones.add(btnResta);
        panelOperaciones.add(btnMulti);
        panelOperaciones.add(btnDiv);
        panelOperaciones.add(btnPot);
        panelOperaciones.add(btnRaiz);

        add(panelOperaciones, BorderLayout.CENTER);

        // Panel de botones de control
        JPanel panelControl = new JPanel(new FlowLayout());
        btnLimpiar = new JButton("Limpiar");
        btnSalir = new JButton("Salir");
        panelControl.add(btnLimpiar);
        panelControl.add(btnSalir);

        add(panelControl, BorderLayout.SOUTH);

        // Lógica de los botones
        btnSuma.addActionListener(e -> calcular("suma"));
        btnResta.addActionListener(e -> calcular("resta"));
        btnMulti.addActionListener(e -> calcular("multi"));
        btnDiv.addActionListener(e -> calcular("div"));
        btnPot.addActionListener(e -> calcular("pot"));
        btnRaiz.addActionListener(e -> calcular("raiz"));

        btnLimpiar.addActionListener(e -> {
            txtNum1.setText("");
            txtNum2.setText("");
            txtResultado.setText("");
        });

        btnSalir.addActionListener(e -> System.exit(0));
    }

    private void calcular(String operacion) {
        try {
            double n1 = Double.parseDouble(txtNum1.getText());
            double n2 = txtNum2.getText().isEmpty() ? 0 : Double.parseDouble(txtNum2.getText());
            double res = 0;

            switch (operacion) {
                case "suma": res = n1 + n2; break;
                case "resta": res = n1 - n2; break;
                case "multi": res = n1 * n2; break;
                case "div": 
                    if (n2 == 0) { JOptionPane.showMessageDialog(this, "No se puede dividir por cero"); return; }
                    res = n1 / n2; break;
                case "pot": res = Math.pow(n1, n2); break;
                case "raiz": res = Math.sqrt(n1); break;
            }
            txtResultado.setText(String.valueOf(res));
        } catch (NumberFormatException ex) {
            JOptionPane.showMessageDialog(this, "Por favor ingrese números válidos.", "Error", JOptionPane.ERROR_MESSAGE);
        }
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> new Tarea2().setVisible(true));
    }
}