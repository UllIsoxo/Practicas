CREATE DATABASE IF NOT EXISTS forja_rpg
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;
USE forja_rpg;

CREATE TABLE IF NOT EXISTS personaje (
    id_personaje INT NOT NULL AUTO_INCREMENT,
    nombre VARCHAR(60) NOT NULL,
    clase VARCHAR(40) NOT NULL,
    nivel INT NOT NULL DEFAULT 1,
    experiencia INT NOT NULL DEFAULT 0,
    PRIMARY KEY (id_personaje),
    CONSTRAINT uq_personaje_nombre UNIQUE (nombre),
    CONSTRAINT chk_personaje_nivel CHECK (nivel >= 1),
    CONSTRAINT chk_personaje_experiencia CHECK (experiencia >= 0)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS objeto (
    id_objeto INT NOT NULL AUTO_INCREMENT,
    nombre VARCHAR(80) NOT NULL,
    tipo VARCHAR(30) NOT NULL,
    rareza VARCHAR(20) NOT NULL DEFAULT 'Comun',
    descripcion VARCHAR(255),
    PRIMARY KEY (id_objeto),
    CONSTRAINT uq_objeto_nombre UNIQUE (nombre),
    CONSTRAINT chk_objeto_tipo CHECK (tipo IN ('Material', 'Arma', 'Armadura', 'Consumible', 'Reliquia')),
    CONSTRAINT chk_objeto_rareza CHECK (rareza IN ('Comun', 'Poco comun', 'Raro', 'Epico', 'Legendario'))
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS inventario (
    id_personaje INT NOT NULL,
    id_objeto INT NOT NULL,
    cantidad INT NOT NULL,
    PRIMARY KEY (id_personaje, id_objeto),
    CONSTRAINT chk_inventario_cantidad CHECK (cantidad > 0),
    CONSTRAINT fk_inventario_personaje
        FOREIGN KEY (id_personaje) REFERENCES personaje(id_personaje)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_inventario_objeto
        FOREIGN KEY (id_objeto) REFERENCES objeto(id_objeto)
        ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS receta (
    id_receta INT NOT NULL AUTO_INCREMENT,
    nombre VARCHAR(80) NOT NULL,
    id_objeto_resultado INT NOT NULL,
    cantidad_resultado INT NOT NULL DEFAULT 1,
    nivel_requerido INT NOT NULL DEFAULT 1,
    PRIMARY KEY (id_receta),
    CONSTRAINT uq_receta_nombre UNIQUE (nombre),
    CONSTRAINT chk_receta_cantidad CHECK (cantidad_resultado > 0),
    CONSTRAINT chk_receta_nivel CHECK (nivel_requerido >= 1),
    CONSTRAINT fk_receta_resultado
        FOREIGN KEY (id_objeto_resultado) REFERENCES objeto(id_objeto)
        ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS receta_ingrediente (
    id_receta INT NOT NULL,
    id_objeto INT NOT NULL,
    cantidad INT NOT NULL,
    PRIMARY KEY (id_receta, id_objeto),
    CONSTRAINT chk_ingrediente_cantidad CHECK (cantidad > 0),
    CONSTRAINT fk_ingrediente_receta
        FOREIGN KEY (id_receta) REFERENCES receta(id_receta)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_ingrediente_objeto
        FOREIGN KEY (id_objeto) REFERENCES objeto(id_objeto)
        ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS fabricacion (
    id_fabricacion INT NOT NULL AUTO_INCREMENT,
    id_personaje INT NOT NULL,
    id_receta INT NOT NULL,
    cantidad INT NOT NULL DEFAULT 1,
    fecha DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (id_fabricacion),
    CONSTRAINT chk_fabricacion_cantidad CHECK (cantidad > 0),
    CONSTRAINT fk_fabricacion_personaje
        FOREIGN KEY (id_personaje) REFERENCES personaje(id_personaje)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_fabricacion_receta
        FOREIGN KEY (id_receta) REFERENCES receta(id_receta)
        ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

DROP TRIGGER IF EXISTS trg_fabricacion_validar;
DROP TRIGGER IF EXISTS trg_fabricacion_aplicar;
DROP TRIGGER IF EXISTS trg_fabricacion_editar_validar;
DROP TRIGGER IF EXISTS trg_fabricacion_editar_aplicar;
DROP TRIGGER IF EXISTS trg_fabricacion_borrar_validar;
DROP TRIGGER IF EXISTS trg_fabricacion_borrar_aplicar;
DROP TRIGGER IF EXISTS trg_receta_proteger_historial;
DROP TRIGGER IF EXISTS trg_ingrediente_insertar_proteger_historial;
DROP TRIGGER IF EXISTS trg_ingrediente_editar_proteger_historial;
DROP TRIGGER IF EXISTS trg_ingrediente_borrar_proteger_historial;

DELIMITER //

CREATE TRIGGER trg_receta_proteger_historial
BEFORE UPDATE ON receta
FOR EACH ROW
BEGIN
    IF EXISTS (
        SELECT 1
          FROM fabricacion
         WHERE id_receta = OLD.id_receta
    ) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'No se puede cambiar una receta que ya tiene fabricaciones registradas';
    END IF;
END//

CREATE TRIGGER trg_ingrediente_insertar_proteger_historial
BEFORE INSERT ON receta_ingrediente
FOR EACH ROW
BEGIN
    IF EXISTS (
        SELECT 1
          FROM fabricacion
         WHERE id_receta = NEW.id_receta
    ) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'No se pueden cambiar los materiales de una receta con fabricaciones registradas';
    END IF;

    IF EXISTS (
        SELECT 1
          FROM receta
         WHERE id_receta = NEW.id_receta
           AND id_objeto_resultado = NEW.id_objeto
    ) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El objeto fabricado no puede ser tambien un ingrediente de su receta';
    END IF;
END//

CREATE TRIGGER trg_ingrediente_editar_proteger_historial
BEFORE UPDATE ON receta_ingrediente
FOR EACH ROW
BEGIN
    IF EXISTS (
        SELECT 1
          FROM fabricacion
         WHERE id_receta = OLD.id_receta
    ) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'No se pueden cambiar los materiales de una receta con fabricaciones registradas';
    END IF;

    IF EXISTS (
        SELECT 1
          FROM receta
         WHERE id_receta = NEW.id_receta
           AND id_objeto_resultado = NEW.id_objeto
    ) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El objeto fabricado no puede ser tambien un ingrediente de su receta';
    END IF;
END//

CREATE TRIGGER trg_ingrediente_borrar_proteger_historial
BEFORE DELETE ON receta_ingrediente
FOR EACH ROW
BEGIN
    IF EXISTS (
        SELECT 1
          FROM fabricacion
         WHERE id_receta = OLD.id_receta
    ) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'No se pueden cambiar los materiales de una receta con fabricaciones registradas';
    END IF;
END//

CREATE TRIGGER trg_fabricacion_validar
BEFORE INSERT ON fabricacion
FOR EACH ROW
BEGIN
    DECLARE v_nivel_personaje INT;
    DECLARE v_nivel_requerido INT;
    DECLARE v_num_ingredientes INT DEFAULT 0;
    DECLARE v_faltantes INT DEFAULT 0;

    IF NEW.cantidad < 1 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'La cantidad de fabricaciones debe ser mayor que cero';
    END IF;

    SELECT nivel
      INTO v_nivel_personaje
      FROM personaje
     WHERE id_personaje = NEW.id_personaje;

    SELECT nivel_requerido
      INTO v_nivel_requerido
      FROM receta
     WHERE id_receta = NEW.id_receta;

    IF v_nivel_personaje < v_nivel_requerido THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El personaje no tiene el nivel necesario para esta receta';
    END IF;

    SELECT COUNT(*)
      INTO v_num_ingredientes
      FROM receta_ingrediente
     WHERE id_receta = NEW.id_receta;

    IF v_num_ingredientes = 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'La receta necesita al menos un ingrediente';
    END IF;

    SELECT COUNT(*)
      INTO v_faltantes
      FROM receta_ingrediente ri
      LEFT JOIN inventario i
        ON i.id_personaje = NEW.id_personaje
       AND i.id_objeto = ri.id_objeto
     WHERE ri.id_receta = NEW.id_receta
       AND COALESCE(i.cantidad, 0) < ri.cantidad * NEW.cantidad;

    IF v_faltantes > 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'No hay suficientes materiales en el inventario';
    END IF;
END//

CREATE TRIGGER trg_fabricacion_editar_validar
BEFORE UPDATE ON fabricacion
FOR EACH ROW
BEGIN
    DECLARE v_diferencia INT;
    DECLARE v_nivel_personaje INT;
    DECLARE v_nivel_requerido INT;
    DECLARE v_objeto_resultado INT;
    DECLARE v_cantidad_resultado INT;
    DECLARE v_faltantes INT DEFAULT 0;
    DECLARE v_disponibles INT DEFAULT 0;

    IF NEW.id_personaje <> OLD.id_personaje OR NEW.id_receta <> OLD.id_receta THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Para conservar la mochila solo se permite ajustar la cantidad fabricada';
    END IF;

    IF NEW.cantidad < 1 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'La cantidad de fabricaciones debe ser mayor que cero';
    END IF;

    SET v_diferencia = NEW.cantidad - OLD.cantidad;

    IF v_diferencia > 0 THEN
        SELECT p.nivel, r.nivel_requerido
          INTO v_nivel_personaje, v_nivel_requerido
          FROM personaje p
          JOIN receta r ON r.id_receta = OLD.id_receta
         WHERE p.id_personaje = OLD.id_personaje;

        IF v_nivel_personaje < v_nivel_requerido THEN
            SIGNAL SQLSTATE '45000'
                SET MESSAGE_TEXT = 'El personaje no tiene el nivel necesario para aumentar esta fabricacion';
        END IF;

        SELECT COUNT(*)
          INTO v_faltantes
          FROM receta_ingrediente ri
          LEFT JOIN inventario i
            ON i.id_personaje = OLD.id_personaje
           AND i.id_objeto = ri.id_objeto
         WHERE ri.id_receta = OLD.id_receta
           AND COALESCE(i.cantidad, 0) < ri.cantidad * v_diferencia;

        IF v_faltantes > 0 THEN
            SIGNAL SQLSTATE '45000'
                SET MESSAGE_TEXT = 'No hay suficientes materiales para aumentar esta fabricacion';
        END IF;
    ELSEIF v_diferencia < 0 THEN
        SELECT id_objeto_resultado, cantidad_resultado
          INTO v_objeto_resultado, v_cantidad_resultado
          FROM receta
         WHERE id_receta = OLD.id_receta;

        SELECT COALESCE(cantidad, 0)
          INTO v_disponibles
          FROM inventario
         WHERE id_personaje = OLD.id_personaje
           AND id_objeto = v_objeto_resultado;

        IF v_disponibles < v_cantidad_resultado * ABS(v_diferencia) THEN
            SIGNAL SQLSTATE '45000'
                SET MESSAGE_TEXT = 'No hay suficientes objetos fabricados en la mochila para reducir el registro';
        END IF;
    END IF;
END//

CREATE TRIGGER trg_fabricacion_editar_aplicar
AFTER UPDATE ON fabricacion
FOR EACH ROW
BEGIN
    DECLARE v_diferencia INT;

    SET v_diferencia = NEW.cantidad - OLD.cantidad;

    IF v_diferencia > 0 THEN
        DELETE i
          FROM inventario i
          JOIN receta_ingrediente ri
            ON ri.id_objeto = i.id_objeto
         WHERE i.id_personaje = OLD.id_personaje
           AND ri.id_receta = OLD.id_receta
           AND i.cantidad = ri.cantidad * v_diferencia;

        UPDATE inventario i
        JOIN receta_ingrediente ri
          ON ri.id_objeto = i.id_objeto
           SET i.cantidad = i.cantidad - (ri.cantidad * v_diferencia)
         WHERE i.id_personaje = OLD.id_personaje
           AND ri.id_receta = OLD.id_receta
           AND i.cantidad > ri.cantidad * v_diferencia;

        INSERT INTO inventario (id_personaje, id_objeto, cantidad)
        SELECT OLD.id_personaje, r.id_objeto_resultado, r.cantidad_resultado * v_diferencia
          FROM receta r
         WHERE r.id_receta = OLD.id_receta
        ON DUPLICATE KEY UPDATE cantidad = inventario.cantidad + VALUES(cantidad);
    ELSEIF v_diferencia < 0 THEN
        INSERT INTO inventario (id_personaje, id_objeto, cantidad)
        SELECT OLD.id_personaje, ri.id_objeto, ri.cantidad * ABS(v_diferencia)
          FROM receta_ingrediente ri
         WHERE ri.id_receta = OLD.id_receta
        ON DUPLICATE KEY UPDATE cantidad = inventario.cantidad + VALUES(cantidad);

        DELETE i
          FROM inventario i
          JOIN receta r ON r.id_objeto_resultado = i.id_objeto
         WHERE r.id_receta = OLD.id_receta
           AND i.id_personaje = OLD.id_personaje
           AND i.cantidad = r.cantidad_resultado * ABS(v_diferencia);

        UPDATE inventario i
        JOIN receta r ON r.id_objeto_resultado = i.id_objeto
           SET i.cantidad = i.cantidad - (r.cantidad_resultado * ABS(v_diferencia))
         WHERE r.id_receta = OLD.id_receta
           AND i.id_personaje = OLD.id_personaje
           AND i.cantidad > r.cantidad_resultado * ABS(v_diferencia);
    END IF;
END//

CREATE TRIGGER trg_fabricacion_borrar_validar
BEFORE DELETE ON fabricacion
FOR EACH ROW
BEGIN
    DECLARE v_objeto_resultado INT;
    DECLARE v_cantidad_resultado INT;
    DECLARE v_disponibles INT DEFAULT 0;

    SELECT id_objeto_resultado, cantidad_resultado
      INTO v_objeto_resultado, v_cantidad_resultado
      FROM receta
     WHERE id_receta = OLD.id_receta;

    SELECT COALESCE(cantidad, 0)
      INTO v_disponibles
      FROM inventario
     WHERE id_personaje = OLD.id_personaje
       AND id_objeto = v_objeto_resultado;

    IF v_disponibles < v_cantidad_resultado * OLD.cantidad THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'No se puede borrar: los objetos fabricados ya no estan completos en la mochila';
    END IF;
END//

CREATE TRIGGER trg_fabricacion_borrar_aplicar
AFTER DELETE ON fabricacion
FOR EACH ROW
BEGIN
    INSERT INTO inventario (id_personaje, id_objeto, cantidad)
    SELECT OLD.id_personaje, ri.id_objeto, ri.cantidad * OLD.cantidad
      FROM receta_ingrediente ri
     WHERE ri.id_receta = OLD.id_receta
    ON DUPLICATE KEY UPDATE cantidad = inventario.cantidad + VALUES(cantidad);

    DELETE i
      FROM inventario i
      JOIN receta r ON r.id_objeto_resultado = i.id_objeto
     WHERE r.id_receta = OLD.id_receta
       AND i.id_personaje = OLD.id_personaje
       AND i.cantidad = r.cantidad_resultado * OLD.cantidad;

    UPDATE inventario i
    JOIN receta r ON r.id_objeto_resultado = i.id_objeto
       SET i.cantidad = i.cantidad - (r.cantidad_resultado * OLD.cantidad)
     WHERE r.id_receta = OLD.id_receta
       AND i.id_personaje = OLD.id_personaje
       AND i.cantidad > r.cantidad_resultado * OLD.cantidad;
END//

CREATE TRIGGER trg_fabricacion_aplicar
AFTER INSERT ON fabricacion
FOR EACH ROW
BEGIN
    DELETE i
      FROM inventario i
      JOIN receta_ingrediente ri
        ON ri.id_objeto = i.id_objeto
     WHERE i.id_personaje = NEW.id_personaje
       AND ri.id_receta = NEW.id_receta
       AND i.cantidad = ri.cantidad * NEW.cantidad;

    UPDATE inventario i
    JOIN receta_ingrediente ri
      ON ri.id_objeto = i.id_objeto
       SET i.cantidad = i.cantidad - (ri.cantidad * NEW.cantidad)
     WHERE i.id_personaje = NEW.id_personaje
       AND ri.id_receta = NEW.id_receta
       AND i.cantidad > ri.cantidad * NEW.cantidad;

    INSERT INTO inventario (id_personaje, id_objeto, cantidad)
    SELECT NEW.id_personaje,
           r.id_objeto_resultado,
           r.cantidad_resultado * NEW.cantidad
      FROM receta r
     WHERE r.id_receta = NEW.id_receta
    ON DUPLICATE KEY UPDATE cantidad = cantidad + VALUES(cantidad);
END//

DELIMITER ;

INSERT IGNORE INTO personaje (id_personaje, nombre, clase, nivel, experiencia) VALUES
    (1, 'Elyra', 'Herrera', 4, 360),
    (2, 'Orin', 'Explorador', 1, 45);

INSERT IGNORE INTO objeto (id_objeto, nombre, tipo, rareza, descripcion) VALUES
    (1, 'Mineral de hierro', 'Material', 'Comun', 'Mineral extraido de las cavernas del norte.'),
    (2, 'Madera de roble', 'Material', 'Comun', 'Madera resistente para mangos y empunaduras.'),
    (3, 'Hierba lunar', 'Material', 'Poco comun', 'Hierba que conserva energia magica.'),
    (4, 'Espada de aprendiz', 'Arma', 'Poco comun', 'Una espada equilibrada, recien salida de la forja.'),
    (5, 'Pocion de energia', 'Consumible', 'Comun', 'Restaura fuerzas durante la aventura.');

INSERT IGNORE INTO receta (id_receta, nombre, id_objeto_resultado, cantidad_resultado, nivel_requerido) VALUES
    (1, 'Espada de aprendiz', 4, 1, 2),
    (2, 'Pocion de energia', 5, 1, 1);

INSERT IGNORE INTO receta_ingrediente (id_receta, id_objeto, cantidad) VALUES
    (1, 1, 3),
    (1, 2, 1),
    (2, 3, 2);

INSERT IGNORE INTO inventario (id_personaje, id_objeto, cantidad) VALUES
    (1, 1, 6),
    (1, 2, 3),
    (1, 3, 4),
    (2, 1, 1),
    (2, 3, 2);

SELECT 'Base de datos forja_rpg lista. Ejecuta SHOW TABLES para revisar las tablas.' AS resultado;
