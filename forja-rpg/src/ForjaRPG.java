import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Component;
import java.awt.Dimension;
import java.awt.Font;
import java.awt.GridLayout;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;
import javax.swing.BorderFactory;
import javax.swing.JButton;
import javax.swing.JComboBox;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JOptionPane;
import javax.swing.JPanel;
import javax.swing.JPasswordField;
import javax.swing.JScrollPane;
import javax.swing.JSpinner;
import javax.swing.JTabbedPane;
import javax.swing.JTable;
import javax.swing.JTextField;
import javax.swing.SpinnerNumberModel;
import javax.swing.SwingConstants;
import javax.swing.SwingUtilities;
import javax.swing.table.DefaultTableModel;

public final class ForjaRPG extends JFrame {
    private static final long serialVersionUID = 1L;
    private static final Color BACKGROUND = new Color(28, 29, 34);
    private static final Color PANEL = new Color(42, 43, 50);
    private static final Color GOLD = new Color(226, 174, 78);
    private static final Color TEXT = new Color(238, 235, 225);
    private static final String DB_URL =
            "jdbc:mysql://127.0.0.1:3306/forja_rpg?useUnicode=true&characterEncoding=utf8&serverTimezone=UTC";

    private final transient Connection connection;

    private DefaultTableModel characterModel;
    private DefaultTableModel objectModel;
    private DefaultTableModel inventoryModel;
    private DefaultTableModel recipeModel;
    private DefaultTableModel ingredientModel;
    private DefaultTableModel requirementModel;
    private DefaultTableModel historyModel;
    private int selectedFabricationId;

    private JComboBox<Choice> inventoryCharacter;
    private JComboBox<Choice> inventoryObject;
    private JComboBox<Choice> recipeOutput;
    private JComboBox<Choice> ingredientObject;
    private JComboBox<Choice> forgeCharacter;
    private JComboBox<Choice> forgeRecipe;
    private JSpinner craftCount;

    private JTextField characterName;
    private JTextField characterClass;
    private JSpinner characterLevel;
    private JSpinner characterExperience;
    private JTextField objectName;
    private JComboBox<String> objectType;
    private JComboBox<String> objectRarity;
    private JTextField objectDescription;
    private JSpinner inventoryQuantity;
    private JTextField recipeName;
    private JSpinner recipeOutputQuantity;
    private JSpinner recipeLevel;
    private JSpinner ingredientQuantity;

    public ForjaRPG(Connection connection) {
        this.connection = connection;
        setTitle("Forja del Reino | Sistema de crafteo RPG");
        setDefaultCloseOperation(DISPOSE_ON_CLOSE);
        setMinimumSize(new Dimension(920, 660));
        setSize(1100, 740);
        setLocationRelativeTo(null);
        getContentPane().setBackground(BACKGROUND);
        setLayout(new BorderLayout(0, 0));

        JLabel title = new JLabel("FORJA DEL REINO", SwingConstants.CENTER);
        title.setForeground(GOLD);
        title.setFont(new Font("Serif", Font.BOLD, 28));
        title.setBorder(BorderFactory.createEmptyBorder(16, 10, 4, 10));

        JLabel subtitle = new JLabel("Prepara tu equipo antes de la proxima aventura", SwingConstants.CENTER);
        subtitle.setForeground(TEXT);
        subtitle.setBorder(BorderFactory.createEmptyBorder(0, 10, 14, 10));

        JPanel heading = new JPanel(new BorderLayout());
        heading.setBackground(BACKGROUND);
        heading.add(title, BorderLayout.NORTH);
        heading.add(subtitle, BorderLayout.CENTER);
        add(heading, BorderLayout.NORTH);

        JTabbedPane tabs = new JTabbedPane();
        tabs.addTab("Personajes", createCharacterPanel());
        tabs.addTab("Objetos", createObjectPanel());
        tabs.addTab("Mochila", createInventoryPanel());
        tabs.addTab("Recetario", createRecipePanel());
        tabs.addTab("Forja", createForgePanel());
        add(tabs, BorderLayout.CENTER);

        addWindowListener(new WindowAdapter() {
            @Override
            public void windowClosed(WindowEvent event) {
                try {
                    connection.close();
                } catch (SQLException exception) {
                    showError("No se pudo cerrar la conexion a MySQL", exception);
                }
            }
        });

        refreshAll();
    }

    private JPanel createCharacterPanel() {
        JPanel panel = createPage();
        characterModel = tableModel("ID", "Nombre", "Clase", "Nivel", "Experiencia");
        JTable table = createTable(characterModel);

        characterName = new JTextField();
        characterClass = new JTextField();
        characterLevel = new JSpinner(new SpinnerNumberModel(1, 1, 99, 1));
        characterExperience = new JSpinner(new SpinnerNumberModel(0, 0, 2000000000, 10));

        JPanel form = createForm();
        addField(form, "Nombre del heroe", characterName);
        addField(form, "Clase", characterClass);
        addField(form, "Nivel", characterLevel);
        addField(form, "Experiencia", characterExperience);

        int[] selectedId = {0};
        table.getSelectionModel().addListSelectionListener(event -> {
            if (event.getValueIsAdjusting() || table.getSelectedRow() < 0) {
                return;
            }
            int row = table.getSelectedRow();
            selectedId[0] = numberAt(characterModel, row, 0);
            characterName.setText(stringAt(characterModel, row, 1));
            characterClass.setText(stringAt(characterModel, row, 2));
            characterLevel.setValue(numberAt(characterModel, row, 3));
            characterExperience.setValue(numberAt(characterModel, row, 4));
        });

        JButton save = button("Guardar heroe");
        save.addActionListener(event -> runAction("No se pudo guardar el personaje", () -> {
            String name = requiredText(characterName, "El nombre del heroe es obligatorio");
            String heroClass = requiredText(characterClass, "La clase es obligatoria");
            if (selectedId[0] == 0) {
                try (PreparedStatement statement = connection.prepareStatement(
                        "INSERT INTO personaje (nombre, clase, nivel, experiencia) VALUES (?, ?, ?, ?)")) {
                    statement.setString(1, name);
                    statement.setString(2, heroClass);
                    statement.setInt(3, (Integer) characterLevel.getValue());
                    statement.setInt(4, (Integer) characterExperience.getValue());
                    statement.executeUpdate();
                }
            } else {
                try (PreparedStatement statement = connection.prepareStatement(
                        "UPDATE personaje SET nombre = ?, clase = ?, nivel = ?, experiencia = ? WHERE id_personaje = ?")) {
                    statement.setString(1, name);
                    statement.setString(2, heroClass);
                    statement.setInt(3, (Integer) characterLevel.getValue());
                    statement.setInt(4, (Integer) characterExperience.getValue());
                    statement.setInt(5, selectedId[0]);
                    statement.executeUpdate();
                }
            }
            selectedId[0] = 0;
            refreshAll();
            clearCharacterForm();
        }));

        JButton clear = button("Nuevo");
        clear.addActionListener(event -> {
            selectedId[0] = 0;
            table.clearSelection();
            clearCharacterForm();
        });

        JButton delete = button("Retirar personaje");
        delete.addActionListener(event -> {
            if (selectedId[0] == 0 || !confirm("¿Retirar este personaje de la partida?")) {
                return;
            }
            runAction("No se pudo retirar el personaje", () -> {
                try (PreparedStatement statement = connection.prepareStatement(
                        "DELETE FROM personaje WHERE id_personaje = ?")) {
                    statement.setInt(1, selectedId[0]);
                    statement.executeUpdate();
                }
                selectedId[0] = 0;
                refreshAll();
                clearCharacterForm();
            });
        });

        JPanel actions = new JPanel();
        actions.setBackground(PANEL);
        actions.add(save);
        actions.add(clear);
        actions.add(delete);
        panel.add(form, BorderLayout.NORTH);
        panel.add(new JScrollPane(table), BorderLayout.CENTER);
        panel.add(actions, BorderLayout.SOUTH);
        return panel;
    }

    private JPanel createObjectPanel() {
        JPanel panel = createPage();
        objectModel = tableModel("ID", "Nombre", "Tipo", "Rareza", "Descripcion");
        JTable table = createTable(objectModel);

        objectName = new JTextField();
        objectType = new JComboBox<>(new String[] {"Material", "Arma", "Armadura", "Consumible", "Reliquia"});
        objectRarity = new JComboBox<>(new String[] {"Comun", "Poco comun", "Raro", "Epico", "Legendario"});
        objectDescription = new JTextField();

        JPanel form = createForm();
        addField(form, "Nombre del objeto", objectName);
        addField(form, "Tipo", objectType);
        addField(form, "Rareza", objectRarity);
        addField(form, "Descripcion", objectDescription);

        int[] selectedId = {0};
        table.getSelectionModel().addListSelectionListener(event -> {
            if (event.getValueIsAdjusting() || table.getSelectedRow() < 0) {
                return;
            }
            int row = table.getSelectedRow();
            selectedId[0] = numberAt(objectModel, row, 0);
            objectName.setText(stringAt(objectModel, row, 1));
            objectType.setSelectedItem(stringAt(objectModel, row, 2));
            objectRarity.setSelectedItem(stringAt(objectModel, row, 3));
            objectDescription.setText(stringAt(objectModel, row, 4));
        });

        JButton save = button("Guardar objeto");
        save.addActionListener(event -> runAction("No se pudo guardar el objeto", () -> {
            String name = requiredText(objectName, "El nombre del objeto es obligatorio");
            String description = objectDescription.getText().trim();
            if (selectedId[0] == 0) {
                try (PreparedStatement statement = connection.prepareStatement(
                        "INSERT INTO objeto (nombre, tipo, rareza, descripcion) VALUES (?, ?, ?, ?)")) {
                    bindObject(statement, name, description);
                    statement.executeUpdate();
                }
            } else {
                try (PreparedStatement statement = connection.prepareStatement(
                        "UPDATE objeto SET nombre = ?, tipo = ?, rareza = ?, descripcion = ? WHERE id_objeto = ?")) {
                    bindObject(statement, name, description);
                    statement.setInt(5, selectedId[0]);
                    statement.executeUpdate();
                }
            }
            selectedId[0] = 0;
            refreshAll();
            clearObjectForm();
        }));

        JButton clear = button("Nuevo");
        clear.addActionListener(event -> {
            selectedId[0] = 0;
            table.clearSelection();
            clearObjectForm();
        });

        JButton delete = button("Descartar objeto");
        delete.addActionListener(event -> {
            if (selectedId[0] == 0 || !confirm("¿Descartar este objeto del mundo?")) {
                return;
            }
            runAction("No se pudo descartar el objeto", () -> {
                try (PreparedStatement statement = connection.prepareStatement(
                        "DELETE FROM objeto WHERE id_objeto = ?")) {
                    statement.setInt(1, selectedId[0]);
                    statement.executeUpdate();
                }
                selectedId[0] = 0;
                refreshAll();
                clearObjectForm();
            });
        });

        JPanel actions = new JPanel();
        actions.setBackground(PANEL);
        actions.add(save);
        actions.add(clear);
        actions.add(delete);
        panel.add(form, BorderLayout.NORTH);
        panel.add(new JScrollPane(table), BorderLayout.CENTER);
        panel.add(actions, BorderLayout.SOUTH);
        return panel;
    }

    private JPanel createInventoryPanel() {
        JPanel panel = createPage();
        inventoryModel = tableModel("ID heroe", "ID objeto", "Heroe", "Objeto", "Cantidad");
        JTable table = createTable(inventoryModel);

        inventoryCharacter = new JComboBox<>();
        inventoryObject = new JComboBox<>();
        inventoryQuantity = new JSpinner(new SpinnerNumberModel(1, 1, 1000000, 1));

        JPanel form = createForm();
        addField(form, "Heroe", inventoryCharacter);
        addField(form, "Objeto", inventoryObject);
        addField(form, "Cantidad", inventoryQuantity);

        int[] selectedHero = {0};
        int[] selectedObject = {0};
        table.getSelectionModel().addListSelectionListener(event -> {
            if (event.getValueIsAdjusting() || table.getSelectedRow() < 0) {
                return;
            }
            int row = table.getSelectedRow();
            selectedHero[0] = numberAt(inventoryModel, row, 0);
            selectedObject[0] = numberAt(inventoryModel, row, 1);
            selectChoice(inventoryCharacter, selectedHero[0]);
            selectChoice(inventoryObject, selectedObject[0]);
            inventoryQuantity.setValue(numberAt(inventoryModel, row, 4));
        });

        JButton save = button("Guardar en mochila");
        save.addActionListener(event -> runAction("No se pudo guardar el inventario", () -> {
            Choice hero = selectedChoice(inventoryCharacter, "Selecciona un heroe");
            Choice item = selectedChoice(inventoryObject, "Selecciona un objeto");
            try (PreparedStatement statement = connection.prepareStatement(
                    "INSERT INTO inventario (id_personaje, id_objeto, cantidad) VALUES (?, ?, ?) "
                            + "ON DUPLICATE KEY UPDATE cantidad = VALUES(cantidad)")) {
                statement.setInt(1, hero.id);
                statement.setInt(2, item.id);
                statement.setInt(3, (Integer) inventoryQuantity.getValue());
                statement.executeUpdate();
            }
            selectedHero[0] = 0;
            selectedObject[0] = 0;
            refreshAll();
        }));

        JButton clear = button("Nueva entrada");
        clear.addActionListener(event -> {
            selectedHero[0] = 0;
            selectedObject[0] = 0;
            table.clearSelection();
            inventoryQuantity.setValue(1);
        });

        JButton remove = button("Quitar de mochila");
        remove.addActionListener(event -> {
            if (selectedHero[0] == 0 || selectedObject[0] == 0
                    || !confirm("¿Quitar este objeto de la mochila?")) {
                return;
            }
            runAction("No se pudo quitar el objeto", () -> {
                try (PreparedStatement statement = connection.prepareStatement(
                        "DELETE FROM inventario WHERE id_personaje = ? AND id_objeto = ?")) {
                    statement.setInt(1, selectedHero[0]);
                    statement.setInt(2, selectedObject[0]);
                    statement.executeUpdate();
                }
                selectedHero[0] = 0;
                selectedObject[0] = 0;
                refreshAll();
            });
        });

        JPanel actions = new JPanel();
        actions.setBackground(PANEL);
        actions.add(save);
        actions.add(clear);
        actions.add(remove);
        panel.add(form, BorderLayout.NORTH);
        panel.add(new JScrollPane(table), BorderLayout.CENTER);
        panel.add(actions, BorderLayout.SOUTH);
        return panel;
    }

    private JPanel createRecipePanel() {
        JPanel panel = createPage();
        recipeModel = tableModel("ID", "Receta", "Resultado", "Unidades", "Nivel");
        ingredientModel = tableModel("ID objeto", "Ingrediente", "Cantidad");
        JTable recipes = createTable(recipeModel);
        JTable ingredients = createTable(ingredientModel);

        recipeName = new JTextField();
        recipeOutput = new JComboBox<>();
        recipeOutputQuantity = new JSpinner(new SpinnerNumberModel(1, 1, 1000000, 1));
        recipeLevel = new JSpinner(new SpinnerNumberModel(1, 1, 99, 1));
        ingredientObject = new JComboBox<>();
        ingredientQuantity = new JSpinner(new SpinnerNumberModel(1, 1, 1000000, 1));

        JPanel recipeForm = createForm();
        addField(recipeForm, "Nombre de receta", recipeName);
        addField(recipeForm, "Objeto creado", recipeOutput);
        addField(recipeForm, "Unidades creadas", recipeOutputQuantity);
        addField(recipeForm, "Nivel minimo", recipeLevel);

        JPanel ingredientForm = createForm();
        addField(ingredientForm, "Material necesario", ingredientObject);
        addField(ingredientForm, "Cantidad requerida", ingredientQuantity);

        int[] selectedRecipe = {0};
        int[] selectedIngredient = {0};
        recipes.getSelectionModel().addListSelectionListener(event -> {
            if (event.getValueIsAdjusting() || recipes.getSelectedRow() < 0) {
                return;
            }
            int row = recipes.getSelectedRow();
            selectedRecipe[0] = numberAt(recipeModel, row, 0);
            recipeName.setText(stringAt(recipeModel, row, 1));
            recipeOutputQuantity.setValue(numberAt(recipeModel, row, 3));
            recipeLevel.setValue(numberAt(recipeModel, row, 4));
            runAction("No se pudo abrir la receta", () -> {
                try (PreparedStatement statement = connection.prepareStatement(
                        "SELECT id_objeto_resultado FROM receta WHERE id_receta = ?")) {
                    statement.setInt(1, selectedRecipe[0]);
                    try (ResultSet result = statement.executeQuery()) {
                        if (result.next()) {
                            selectChoice(recipeOutput, result.getInt(1));
                        }
                    }
                }
                refreshIngredients(selectedRecipe[0]);
            });
        });

        ingredients.getSelectionModel().addListSelectionListener(event -> {
            if (event.getValueIsAdjusting() || ingredients.getSelectedRow() < 0) {
                return;
            }
            int row = ingredients.getSelectedRow();
            selectedIngredient[0] = numberAt(ingredientModel, row, 0);
            selectChoice(ingredientObject, selectedIngredient[0]);
            ingredientQuantity.setValue(numberAt(ingredientModel, row, 2));
        });

        JButton saveRecipe = button("Guardar receta");
        saveRecipe.addActionListener(event -> runAction("No se pudo guardar la receta", () -> {
            String name = requiredText(recipeName, "El nombre de la receta es obligatorio");
            Choice result = selectedChoice(recipeOutput, "Selecciona el objeto que se fabricara");
            if (selectedRecipe[0] == 0) {
                try (PreparedStatement statement = connection.prepareStatement(
                        "INSERT INTO receta (nombre, id_objeto_resultado, cantidad_resultado, nivel_requerido) "
                                + "VALUES (?, ?, ?, ?)")) {
                    bindRecipe(statement, name, result.id);
                    statement.executeUpdate();
                }
            } else {
                try (PreparedStatement statement = connection.prepareStatement(
                        "UPDATE receta SET nombre = ?, id_objeto_resultado = ?, cantidad_resultado = ?, "
                                + "nivel_requerido = ? WHERE id_receta = ?")) {
                    bindRecipe(statement, name, result.id);
                    statement.setInt(5, selectedRecipe[0]);
                    statement.executeUpdate();
                }
            }
            selectedRecipe[0] = 0;
            selectedIngredient[0] = 0;
            refreshAll();
            clearRecipeForm();
        }));

        JButton newRecipe = button("Nueva receta");
        newRecipe.addActionListener(event -> {
            selectedRecipe[0] = 0;
            selectedIngredient[0] = 0;
            recipes.clearSelection();
            ingredients.clearSelection();
            clearRecipeForm();
            clearTable(ingredientModel);
        });

        JButton deleteRecipe = button("Olvidar receta");
        deleteRecipe.addActionListener(event -> {
            if (selectedRecipe[0] == 0 || !confirm("¿Eliminar esta receta del recetario?")) {
                return;
            }
            runAction("No se pudo eliminar la receta", () -> {
                try (PreparedStatement statement = connection.prepareStatement(
                        "DELETE FROM receta WHERE id_receta = ?")) {
                    statement.setInt(1, selectedRecipe[0]);
                    statement.executeUpdate();
                }
                selectedRecipe[0] = 0;
                refreshAll();
                clearRecipeForm();
            });
        });

        JButton saveIngredient = button("Agregar / actualizar material");
        saveIngredient.addActionListener(event -> runAction("No se pudo guardar el material", () -> {
            if (selectedRecipe[0] == 0) {
                throw new IllegalArgumentException("Primero selecciona o guarda una receta");
            }
            Choice item = selectedChoice(ingredientObject, "Selecciona un material");
            try (PreparedStatement statement = connection.prepareStatement(
                    "INSERT INTO receta_ingrediente (id_receta, id_objeto, cantidad) VALUES (?, ?, ?) "
                            + "ON DUPLICATE KEY UPDATE cantidad = VALUES(cantidad)")) {
                statement.setInt(1, selectedRecipe[0]);
                statement.setInt(2, item.id);
                statement.setInt(3, (Integer) ingredientQuantity.getValue());
                statement.executeUpdate();
            }
            selectedIngredient[0] = item.id;
            refreshIngredients(selectedRecipe[0]);
        }));

        JButton deleteIngredient = button("Quitar material");
        deleteIngredient.addActionListener(event -> {
            if (selectedRecipe[0] == 0 || selectedIngredient[0] == 0
                    || !confirm("¿Quitar este material de la receta?")) {
                return;
            }
            runAction("No se pudo quitar el material", () -> {
                try (PreparedStatement statement = connection.prepareStatement(
                        "DELETE FROM receta_ingrediente WHERE id_receta = ? AND id_objeto = ?")) {
                    statement.setInt(1, selectedRecipe[0]);
                    statement.setInt(2, selectedIngredient[0]);
                    statement.executeUpdate();
                }
                selectedIngredient[0] = 0;
                refreshIngredients(selectedRecipe[0]);
            });
        });

        JPanel recipeActions = new JPanel();
        recipeActions.setBackground(PANEL);
        recipeActions.add(saveRecipe);
        recipeActions.add(newRecipe);
        recipeActions.add(deleteRecipe);

        JPanel ingredientActions = new JPanel();
        ingredientActions.setBackground(PANEL);
        ingredientActions.add(saveIngredient);
        ingredientActions.add(deleteIngredient);

        JPanel recipeSide = new JPanel(new BorderLayout(8, 8));
        recipeSide.setBackground(BACKGROUND);
        recipeSide.add(recipeForm, BorderLayout.NORTH);
        recipeSide.add(new JScrollPane(recipes), BorderLayout.CENTER);
        recipeSide.add(recipeActions, BorderLayout.SOUTH);

        JPanel ingredientSide = new JPanel(new BorderLayout(8, 8));
        ingredientSide.setBackground(BACKGROUND);
        ingredientSide.add(ingredientForm, BorderLayout.NORTH);
        ingredientSide.add(new JScrollPane(ingredients), BorderLayout.CENTER);
        ingredientSide.add(ingredientActions, BorderLayout.SOUTH);

        JPanel split = new JPanel(new GridLayout(1, 2, 12, 0));
        split.setBackground(BACKGROUND);
        split.add(recipeSide);
        split.add(ingredientSide);
        panel.add(split, BorderLayout.CENTER);
        return panel;
    }

    private JPanel createForgePanel() {
        JPanel panel = createPage();
        forgeCharacter = new JComboBox<>();
        forgeRecipe = new JComboBox<>();
        craftCount = new JSpinner(new SpinnerNumberModel(1, 1, 1000, 1));
        requirementModel = tableModel("Material", "Necesario", "En mochila");
        historyModel = tableModel("ID", "ID heroe", "ID receta", "Fecha", "Heroe", "Receta",
                "Fabricaciones", "Objetos obtenidos");
        JTable requirements = createTable(requirementModel);
        JTable history = createTable(historyModel);
        history.setAutoCreateRowSorter(true);
        hideColumn(history, 0);
        hideColumn(history, 1);
        hideColumn(history, 2);

        history.getSelectionModel().addListSelectionListener(event -> {
            if (event.getValueIsAdjusting() || history.getSelectedRow() < 0) {
                return;
            }
            int row = history.convertRowIndexToModel(history.getSelectedRow());
            selectedFabricationId = numberAt(historyModel, row, 0);
            selectChoice(forgeCharacter, numberAt(historyModel, row, 1));
            selectChoice(forgeRecipe, numberAt(historyModel, row, 2));
            craftCount.setValue(numberAt(historyModel, row, 6));
            refreshRequirementsSafely();
        });

        JPanel form = createForm();
        addField(form, "Heroe", forgeCharacter);
        addField(form, "Receta", forgeRecipe);
        addField(form, "Veces a fabricar", craftCount);

        JLabel instructions = new JLabel("La forja valida nivel y materiales; al crear, actualiza la mochila.");
        instructions.setForeground(TEXT);

        JButton craft = button("Forjar objeto");
        craft.addActionListener(event -> runAction("La forja no pudo completar la fabricacion", () -> {
            Choice hero = selectedChoice(forgeCharacter, "Selecciona un heroe");
            Choice recipe = selectedChoice(forgeRecipe, "Selecciona una receta");
            int repetitions = (Integer) craftCount.getValue();
            String outputName;
            try (PreparedStatement statement = connection.prepareStatement(
                    "SELECT o.nombre FROM receta r JOIN objeto o ON o.id_objeto = r.id_objeto_resultado "
                            + "WHERE r.id_receta = ?")) {
                statement.setInt(1, recipe.id);
                try (ResultSet result = statement.executeQuery()) {
                    if (!result.next()) {
                        throw new SQLException("La receta seleccionada ya no existe");
                    }
                    outputName = result.getString(1);
                }
            }

            try (PreparedStatement statement = connection.prepareStatement(
                    "INSERT INTO fabricacion (id_personaje, id_receta, cantidad) VALUES (?, ?, ?)")) {
                statement.setInt(1, hero.id);
                statement.setInt(2, recipe.id);
                statement.setInt(3, repetitions);
                statement.executeUpdate();
            }
            selectedFabricationId = 0;
            refreshAll();
            JOptionPane.showMessageDialog(this,
                    "La forja produjo " + repetitions + " tanda(s) de " + outputName + ".",
                    "Fabricacion completada", JOptionPane.INFORMATION_MESSAGE);
        }));

        JButton updateCraft = button("Actualizar fabricacion");
        updateCraft.addActionListener(event -> runAction("No se pudo actualizar la fabricacion", () -> {
            if (selectedFabricationId == 0) {
                throw new IllegalArgumentException("Selecciona una fabricacion del diario");
            }
            try (PreparedStatement statement = connection.prepareStatement(
                    "UPDATE fabricacion SET cantidad = ? WHERE id_fabricacion = ?")) {
                statement.setInt(1, (Integer) craftCount.getValue());
                statement.setInt(2, selectedFabricationId);
                statement.executeUpdate();
            }
            selectedFabricationId = 0;
            refreshAll();
            JOptionPane.showMessageDialog(this,
                    "Se actualizo la fabricacion y la mochila se ajusto automaticamente.",
                    "Registro actualizado", JOptionPane.INFORMATION_MESSAGE);
        }));

        JButton deleteCraft = button("Borrar fabricacion");
        deleteCraft.addActionListener(event -> {
            if (selectedFabricationId == 0) {
                JOptionPane.showMessageDialog(this, "Selecciona una fabricacion del diario.",
                        "Seleccion requerida", JOptionPane.INFORMATION_MESSAGE);
                return;
            }
            if (!confirm("Borrar el registro devolvera sus materiales y retirara el objeto fabricado. "
                    + "Solo es posible si el objeto sigue completo en la mochila. ¿Continuar?")) {
                return;
            }
            runAction("No se pudo borrar la fabricacion", () -> {
                try (PreparedStatement statement = connection.prepareStatement(
                        "DELETE FROM fabricacion WHERE id_fabricacion = ?")) {
                    statement.setInt(1, selectedFabricationId);
                    statement.executeUpdate();
                }
                selectedFabricationId = 0;
                refreshAll();
            });
        });

        forgeCharacter.addActionListener(event -> refreshRequirementsSafely());
        forgeRecipe.addActionListener(event -> refreshRequirementsSafely());

        JPanel top = new JPanel(new BorderLayout(8, 8));
        top.setBackground(BACKGROUND);
        top.add(form, BorderLayout.CENTER);
        JPanel actionArea = new JPanel(new BorderLayout(8, 8));
        actionArea.setBackground(BACKGROUND);
        JPanel forgeActions = new JPanel();
        forgeActions.setBackground(BACKGROUND);
        forgeActions.add(craft);
        forgeActions.add(updateCraft);
        forgeActions.add(deleteCraft);
        actionArea.add(instructions, BorderLayout.NORTH);
        actionArea.add(forgeActions, BorderLayout.CENTER);
        top.add(actionArea, BorderLayout.SOUTH);

        JPanel lower = new JPanel(new GridLayout(2, 1, 8, 8));
        lower.setBackground(BACKGROUND);
        lower.add(titledScroll("Materiales requeridos", requirements));
        lower.add(titledScroll("Diario de la forja", history));

        panel.add(top, BorderLayout.NORTH);
        panel.add(lower, BorderLayout.CENTER);
        return panel;
    }

    private void hideColumn(JTable table, int columnIndex) {
        javax.swing.table.TableColumn column = table.getColumnModel().getColumn(columnIndex);
        column.setMinWidth(0);
        column.setMaxWidth(0);
        column.setPreferredWidth(0);
    }

    private JPanel createPage() {
        JPanel panel = new JPanel(new BorderLayout(10, 10));
        panel.setBackground(BACKGROUND);
        panel.setBorder(BorderFactory.createEmptyBorder(14, 14, 14, 14));
        return panel;
    }

    private JPanel createForm() {
        JPanel form = new JPanel(new GridLayout(0, 2, 10, 8));
        form.setBackground(PANEL);
        form.setBorder(BorderFactory.createEmptyBorder(12, 12, 12, 12));
        return form;
    }

    private void addField(JPanel form, String label, Component input) {
        JLabel caption = new JLabel(label);
        caption.setForeground(TEXT);
        form.add(caption);
        form.add(input);
    }

    private JPanel titledScroll(String title, JTable table) {
        JPanel panel = new JPanel(new BorderLayout(6, 6));
        panel.setBackground(BACKGROUND);
        JLabel label = new JLabel(title);
        label.setForeground(GOLD);
        label.setFont(label.getFont().deriveFont(Font.BOLD, 14f));
        panel.add(label, BorderLayout.NORTH);
        panel.add(new JScrollPane(table), BorderLayout.CENTER);
        return panel;
    }

    private JButton button(String label) {
        JButton button = new JButton(label);
        button.setFocusPainted(false);
        button.setBackground(new Color(80, 61, 38));
        button.setForeground(TEXT);
        return button;
    }

    private JTable createTable(DefaultTableModel model) {
        JTable table = new JTable(model);
        table.setFillsViewportHeight(true);
        table.setSelectionMode(javax.swing.ListSelectionModel.SINGLE_SELECTION);
        table.setRowHeight(24);
        table.getTableHeader().setReorderingAllowed(false);
        return table;
    }

    private DefaultTableModel tableModel(String... columns) {
        return new DefaultTableModel(columns, 0) {
            @Override
            public boolean isCellEditable(int row, int column) {
                return false;
            }
        };
    }

    private void refreshAll() {
        try {
            refreshCharacters();
            refreshObjects();
            refreshInventory();
            refreshRecipes();
            refreshForge();
        } catch (SQLException exception) {
            showError("No se pudieron cargar los datos de la partida", exception);
        }
    }

    private void refreshCharacters() throws SQLException {
        if (characterModel != null) {
            fill(characterModel,
                    "SELECT id_personaje, nombre, clase, nivel, experiencia FROM personaje ORDER BY id_personaje");
        }
        replaceChoices(inventoryCharacter,
                "SELECT id_personaje, nombre FROM personaje ORDER BY nombre");
        replaceChoices(forgeCharacter,
                "SELECT id_personaje, nombre FROM personaje ORDER BY nombre");
    }

    private void refreshObjects() throws SQLException {
        if (objectModel != null) {
            fill(objectModel,
                    "SELECT id_objeto, nombre, tipo, rareza, COALESCE(descripcion, '') FROM objeto ORDER BY id_objeto");
        }
        replaceChoices(inventoryObject,
                "SELECT id_objeto, nombre FROM objeto ORDER BY nombre");
        replaceChoices(recipeOutput,
                "SELECT id_objeto, nombre FROM objeto ORDER BY nombre");
        replaceChoices(ingredientObject,
                "SELECT id_objeto, nombre FROM objeto WHERE tipo = 'Material' ORDER BY nombre");
    }

    private void refreshInventory() throws SQLException {
        if (inventoryModel != null) {
            fill(inventoryModel,
                    "SELECT i.id_personaje, i.id_objeto, p.nombre, o.nombre, i.cantidad "
                            + "FROM inventario i JOIN personaje p ON p.id_personaje = i.id_personaje "
                            + "JOIN objeto o ON o.id_objeto = i.id_objeto "
                            + "ORDER BY p.nombre, o.nombre");
        }
    }

    private void refreshRecipes() throws SQLException {
        if (recipeModel != null) {
            fill(recipeModel,
                    "SELECT r.id_receta, r.nombre, o.nombre, r.cantidad_resultado, r.nivel_requerido "
                            + "FROM receta r JOIN objeto o ON o.id_objeto = r.id_objeto_resultado "
                            + "ORDER BY r.id_receta");
        }
        replaceChoices(forgeRecipe,
                "SELECT id_receta, nombre FROM receta ORDER BY nombre");
        if (forgeRecipe != null && requirementModel != null) {
            refreshRequirements();
        }
    }

    private void refreshForge() throws SQLException {
        if (historyModel != null) {
            selectedFabricationId = 0;
            fill(historyModel,
                    "SELECT f.id_fabricacion, f.id_personaje, f.id_receta, "
                            + "DATE_FORMAT(f.fecha, '%Y-%m-%d %H:%i:%s'), p.nombre, r.nombre, f.cantidad, "
                            + "(r.cantidad_resultado * f.cantidad) "
                            + "FROM fabricacion f JOIN personaje p ON p.id_personaje = f.id_personaje "
                            + "JOIN receta r ON r.id_receta = f.id_receta "
                            + "ORDER BY f.id_fabricacion DESC");
        }
        if (requirementModel != null) {
            refreshRequirements();
        }
    }

    private void refreshRequirements() throws SQLException {
        if (requirementModel == null) {
            return;
        }
        clearTable(requirementModel);
        Choice hero = choiceOrNull(forgeCharacter);
        Choice recipe = choiceOrNull(forgeRecipe);
        if (hero == null || recipe == null) {
            return;
        }

        String sql = "SELECT o.nombre, ri.cantidad * ?, COALESCE(i.cantidad, 0) "
                + "FROM receta_ingrediente ri "
                + "JOIN objeto o ON o.id_objeto = ri.id_objeto "
                + "LEFT JOIN inventario i ON i.id_personaje = ? AND i.id_objeto = ri.id_objeto "
                + "WHERE ri.id_receta = ? ORDER BY o.nombre";
        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setInt(1, (Integer) craftCount.getValue());
            statement.setInt(2, hero.id);
            statement.setInt(3, recipe.id);
            try (ResultSet result = statement.executeQuery()) {
                while (result.next()) {
                    requirementModel.addRow(new Object[] {
                            result.getString(1), result.getInt(2), result.getInt(3)
                    });
                }
            }
        }
    }

    private void refreshRequirementsSafely() {
        try {
            refreshRequirements();
        } catch (SQLException exception) {
            showError("No se pudieron consultar los materiales", exception);
        }
    }

    private void refreshIngredients(int recipeId) throws SQLException {
        if (ingredientModel == null) {
            return;
        }
        fill(ingredientModel,
                "SELECT ri.id_objeto, o.nombre, ri.cantidad "
                        + "FROM receta_ingrediente ri JOIN objeto o ON o.id_objeto = ri.id_objeto "
                        + "WHERE ri.id_receta = " + recipeId + " ORDER BY o.nombre");
    }

    private void fill(DefaultTableModel model, String sql) throws SQLException {
        clearTable(model);
        try (Statement statement = connection.createStatement();
                ResultSet result = statement.executeQuery(sql)) {
            int columnCount = result.getMetaData().getColumnCount();
            while (result.next()) {
                Object[] row = new Object[columnCount];
                for (int column = 0; column < columnCount; column++) {
                    row[column] = result.getObject(column + 1);
                }
                model.addRow(row);
            }
        }
    }

    private void replaceChoices(JComboBox<Choice> combo, String sql) throws SQLException {
        if (combo == null) {
            return;
        }
        Choice previous = choiceOrNull(combo);
        combo.removeAllItems();
        try (Statement statement = connection.createStatement();
                ResultSet result = statement.executeQuery(sql)) {
            while (result.next()) {
                combo.addItem(new Choice(result.getInt(1), result.getString(2)));
            }
        }
        if (previous != null) {
            selectChoice(combo, previous.id);
        }
    }

    private void bindObject(PreparedStatement statement, String name, String description) throws SQLException {
        statement.setString(1, name);
        statement.setString(2, (String) objectType.getSelectedItem());
        statement.setString(3, (String) objectRarity.getSelectedItem());
        if (description.isEmpty()) {
            statement.setNull(4, java.sql.Types.VARCHAR);
        } else {
            statement.setString(4, description);
        }
    }

    private void bindRecipe(PreparedStatement statement, String name, int outputId) throws SQLException {
        statement.setString(1, name);
        statement.setInt(2, outputId);
        statement.setInt(3, (Integer) recipeOutputQuantity.getValue());
        statement.setInt(4, (Integer) recipeLevel.getValue());
    }

    private void clearCharacterForm() {
        characterName.setText("");
        characterClass.setText("");
        characterLevel.setValue(1);
        characterExperience.setValue(0);
    }

    private void clearObjectForm() {
        objectName.setText("");
        objectType.setSelectedIndex(0);
        objectRarity.setSelectedIndex(0);
        objectDescription.setText("");
    }

    private void clearRecipeForm() {
        recipeName.setText("");
        recipeOutputQuantity.setValue(1);
        recipeLevel.setValue(1);
    }

    private void selectChoice(JComboBox<Choice> combo, int id) {
        if (combo == null) {
            return;
        }
        for (int index = 0; index < combo.getItemCount(); index++) {
            Choice choice = combo.getItemAt(index);
            if (choice.id == id) {
                combo.setSelectedIndex(index);
                return;
            }
        }
    }

    private Choice choiceOrNull(JComboBox<Choice> combo) {
        if (combo == null || combo.getSelectedItem() == null) {
            return null;
        }
        return (Choice) combo.getSelectedItem();
    }

    private Choice selectedChoice(JComboBox<Choice> combo, String message) {
        Choice choice = choiceOrNull(combo);
        if (choice == null) {
            throw new IllegalArgumentException(message);
        }
        return choice;
    }

    private String requiredText(JTextField field, String message) {
        String value = field.getText().trim();
        if (value.isEmpty()) {
            throw new IllegalArgumentException(message);
        }
        return value;
    }

    private int numberAt(DefaultTableModel model, int row, int column) {
        return ((Number) model.getValueAt(row, column)).intValue();
    }

    private String stringAt(DefaultTableModel model, int row, int column) {
        Object value = model.getValueAt(row, column);
        return value == null ? "" : value.toString();
    }

    private void clearTable(DefaultTableModel model) {
        model.setRowCount(0);
    }

    private boolean confirm(String message) {
        return JOptionPane.showConfirmDialog(this, message, "Confirmar accion",
                JOptionPane.YES_NO_OPTION, JOptionPane.WARNING_MESSAGE) == JOptionPane.YES_OPTION;
    }

    private void runAction(String title, SqlAction action) {
        try {
            action.run();
        } catch (SQLException | IllegalArgumentException exception) {
            showError(title, exception);
        }
    }

    private void showError(String title, Exception exception) {
        String message = exception.getMessage();
        JOptionPane.showMessageDialog(this,
                message == null ? title : title + ":\n" + message,
                "La accion no se completo", JOptionPane.ERROR_MESSAGE);
    }

    private static Connection promptConnection() throws SQLException, ClassNotFoundException {
        Class.forName("com.mysql.cj.jdbc.Driver");
        JTextField username = new JTextField("root");
        JPasswordField password = new JPasswordField();
        JPanel form = new JPanel(new GridLayout(0, 1, 4, 4));
        form.add(new JLabel("Usuario de MySQL:"));
        form.add(username);
        form.add(new JLabel("Contrasena de MySQL:"));
        form.add(password);
        form.add(new JLabel("Asegurate de iniciar el servidor MySQL local primero."));
        int result = JOptionPane.showConfirmDialog(null, form, "Conectar con MySQL",
                JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);
        if (result != JOptionPane.OK_OPTION) {
            return null;
        }
        String secret = new String(password.getPassword());
        return DriverManager.getConnection(DB_URL, username.getText().trim(), secret);
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> {
            try {
                Connection connection = promptConnection();
                if (connection != null) {
                    new ForjaRPG(connection).setVisible(true);
                }
            } catch (ClassNotFoundException exception) {
                JOptionPane.showMessageDialog(null,
                        "No se encontro MySQL Connector/J. Ejecuta iniciar_forja.cmd para compilar.",
                        "Falta el controlador JDBC", JOptionPane.ERROR_MESSAGE);
            } catch (SQLException exception) {
                JOptionPane.showMessageDialog(null,
                        "No se pudo conectar con forja_rpg en 127.0.0.1:3306.\n"
                                + "Inicia MySQL y confirma el usuario y la contrasena.\n\n"
                                + exception.getMessage(),
                        "Error de conexion", JOptionPane.ERROR_MESSAGE);
            }
        });
    }

    private interface SqlAction {
        void run() throws SQLException;
    }

    private static final class Choice {
        private final int id;
        private final String label;

        private Choice(int id, String label) {
            this.id = id;
            this.label = label;
        }

        @Override
        public String toString() {
            return label;
        }
    }
}