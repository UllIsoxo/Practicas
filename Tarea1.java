import javax.swing.JOptionPane;

public class Tarea1 {
    // Tarea realizada por: Ulises Alvarez Moreno - Matrícula: 333008899 - Fecha: 09/10/2024
    public static void main(String[] args) {
        // Solicitar el nombre al usuario
        String nombre = JOptionPane.showInputDialog(null, "Por favor, ingrese su nombre:");
        
        // Verificar que el usuario haya ingresado algo
        if (nombre != null && !nombre.trim().isEmpty()) {
            // Mostrar mensaje de bienvenida
            JOptionPane.showMessageDialog(null, "¡Hola, " + nombre + "! Bienvenido al sistema.");
        } else {
            JOptionPane.showMessageDialog(null, "No ingresó ningún nombre.", "Error", JOptionPane.ERROR_MESSAGE);
        }
    }
}
