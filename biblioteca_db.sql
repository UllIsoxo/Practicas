CREATE DATABASE IF NOT EXISTS biblioteca_db
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;
USE biblioteca_db;

DROP TABLE IF EXISTS renta;
DROP TABLE IF EXISTS bibliotecario;
DROP TABLE IF EXISTS libro;
DROP TABLE IF EXISTS empleado;
DROP TABLE IF EXISTS biblioteca;

CREATE TABLE biblioteca (
    id_biblioteca INT NOT NULL AUTO_INCREMENT,
    nombre VARCHAR(100) NOT NULL,
    direccion VARCHAR(150) NOT NULL,
    telefono VARCHAR(15),
    PRIMARY KEY (id_biblioteca)
);

CREATE TABLE empleado (
    id_empleado INT NOT NULL AUTO_INCREMENT,
    nombre VARCHAR(60) NOT NULL,
    apellido VARCHAR(60) NOT NULL,
    cargo VARCHAR(40) NOT NULL,
    fecha_contratacion DATE NOT NULL,
    id_biblioteca INT NOT NULL,
    PRIMARY KEY (id_empleado),
    CONSTRAINT fk_empleado_biblioteca
        FOREIGN KEY (id_biblioteca)
        REFERENCES biblioteca(id_biblioteca)
);

CREATE TABLE libro (
    id_libro INT NOT NULL AUTO_INCREMENT,
    nombre VARCHAR(150) NOT NULL,
    autor VARCHAR(100) NOT NULL,
    paginas INT NOT NULL,
    editorial VARCHAR(80) NOT NULL,
    genero VARCHAR(40) NOT NULL,
    edicion VARCHAR(30),
    isbn BIGINT NOT NULL,
    momento DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (id_libro),
    CONSTRAINT uq_libro_isbn UNIQUE (isbn),
    CONSTRAINT chk_libro_paginas CHECK (paginas > 0)
);

CREATE TABLE renta (
    id_renta INT NOT NULL AUTO_INCREMENT,
    fecha_renta DATE NOT NULL,
    fecha_devolucion DATE,
    estado_renta VARCHAR(20) NOT NULL DEFAULT 'Activo',
    monto_multa DECIMAL(8,2) NOT NULL DEFAULT 0.00,
    id_libro INT NOT NULL,
    id_bibliotecario INT NOT NULL,
    id_empleado INT NOT NULL,
    PRIMARY KEY (id_renta),
    CONSTRAINT fk_renta_libro
        FOREIGN KEY (id_libro)
        REFERENCES libro(id_libro),
    CONSTRAINT fk_renta_bibliotecario
        FOREIGN KEY (id_bibliotecario)
        REFERENCES empleado(id_empleado),
    CONSTRAINT fk_renta_empleado
        FOREIGN KEY (id_empleado)
        REFERENCES empleado(id_empleado),
    CONSTRAINT chk_renta_estado
        CHECK (estado_renta IN ('Activo', 'Devuelto', 'Con Retraso')),
    CONSTRAINT chk_renta_multa
        CHECK (monto_multa >= 0)
);

DELIMITER //

/* 3 triggers de la tabla biblioteca */
CREATE TRIGGER trg_biblioteca_nombre_insert
BEFORE INSERT ON biblioteca
FOR EACH ROW
BEGIN
    SET NEW.nombre = TRIM(NEW.nombre);
    IF NEW.nombre = '' THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El nombre de la biblioteca no puede quedar vacio';
    END IF;
END//

CREATE TRIGGER trg_biblioteca_direccion_update
BEFORE UPDATE ON biblioteca
FOR EACH ROW
BEGIN
    SET NEW.direccion = TRIM(NEW.direccion);
    IF NEW.direccion = '' THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'La direccion de la biblioteca no puede quedar vacia';
    END IF;
END//

CREATE TRIGGER trg_biblioteca_telefono_insert
BEFORE INSERT ON biblioteca
FOR EACH ROW
BEGIN
    IF NEW.telefono IS NOT NULL AND NEW.telefono REGEXP '[^0123456789()+ -]' THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El telefono contiene caracteres no permitidos';
    END IF;
END//

/* 3 triggers de la tabla empleado */
CREATE TRIGGER trg_empleado_nombre_insert
BEFORE INSERT ON empleado
FOR EACH ROW
BEGIN
    SET NEW.nombre = TRIM(NEW.nombre);
    SET NEW.apellido = TRIM(NEW.apellido);
    IF NEW.nombre = '' OR NEW.apellido = '' THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Nombre y apellido del empleado son obligatorios';
    END IF;
END//

CREATE TRIGGER trg_empleado_cargo_update
BEFORE UPDATE ON empleado
FOR EACH ROW
BEGIN
    SET NEW.cargo = TRIM(NEW.cargo);
    IF NEW.cargo = '' THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El cargo del empleado no puede quedar vacio';
    END IF;
END//

CREATE TRIGGER trg_empleado_fecha_insert
BEFORE INSERT ON empleado
FOR EACH ROW
BEGIN
    IF NEW.fecha_contratacion > CURDATE() THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'La fecha de contratacion no puede ser futura';
    END IF;
END//

/* 3 triggers de la tabla libro */
CREATE TRIGGER trg_libro_nombre_insert
BEFORE INSERT ON libro
FOR EACH ROW
BEGIN
    SET NEW.nombre = TRIM(NEW.nombre);
    SET NEW.autor = TRIM(NEW.autor);
    IF NEW.nombre = '' OR NEW.autor = '' THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Nombre y autor del libro son obligatorios';
    END IF;
END//

CREATE TRIGGER trg_libro_paginas_update
BEFORE UPDATE ON libro
FOR EACH ROW
BEGIN
    IF NEW.paginas <= 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El numero de paginas debe ser mayor que cero';
    END IF;
END//

CREATE TRIGGER trg_libro_isbn_insert
BEFORE INSERT ON libro
FOR EACH ROW
BEGIN
    IF NEW.isbn < 1000000000 OR NEW.isbn > 9999999999999 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'El ISBN debe contener entre 10 y 13 digitos';
    END IF;
END//

/* 3 triggers de la tabla renta */
CREATE TRIGGER trg_renta_estado_insert
BEFORE INSERT ON renta
FOR EACH ROW
BEGIN
    IF NEW.estado_renta NOT IN ('Activo', 'Devuelto', 'Con Retraso') THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'Estado de renta no valido';
    END IF;
END//

CREATE TRIGGER trg_renta_fechas_insert
BEFORE INSERT ON renta
FOR EACH ROW
BEGIN
    IF NEW.fecha_devolucion IS NOT NULL
        AND NEW.fecha_devolucion < NEW.fecha_renta THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'La devolucion no puede ser anterior a la renta';
    END IF;
END//

CREATE TRIGGER trg_renta_multa_update
BEFORE UPDATE ON renta
FOR EACH ROW
BEGIN
    IF NEW.monto_multa < 0 THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'La multa no puede ser negativa';
    END IF;
END//

DELIMITER ;

INSERT INTO biblioteca (nombre, direccion, telefono) VALUES
('Biblioteca Central', 'Av. Universidad 100', '555100100'),
('Biblioteca Norte', 'Calle Norte 245', '555200200'),
('Biblioteca Sur', 'Calle Sur 380', '555300300');

INSERT INTO empleado (nombre, apellido, cargo, fecha_contratacion, id_biblioteca) VALUES
('Ana', 'Garcia', 'Bibliotecario', '2020-02-15', 1),
('Luis', 'Ramirez', 'Supervisor', '2018-06-10', 2),
('Maria', 'Lopez', 'Bibliotecario', '2021-09-20', 3);

INSERT INTO libro (nombre, autor, paginas, editorial, genero, edicion, isbn) VALUES
('El Quijote', 'Miguel de Cervantes', 863, 'Santillana', 'Clasico', 'Primera', 9788420412146),
('Cien anos de soledad', 'Gabriel Garcia Marquez', 471, 'Sudamericana', 'Realismo magico', 'Segunda', 9780307474728),
('Fundamentos de Base de Datos', 'Ramez Elmasri', 1056, 'Pearson', 'Tecnologia', 'Septima', 9780133970777);

INSERT INTO renta (fecha_renta, fecha_devolucion, estado_renta, monto_multa, id_libro, id_bibliotecario, id_empleado) VALUES
('2026-10-01', '2026-10-15', 'Devuelto', 0.00, 1, 1, 1),
('2026-10-05', '2026-10-20', 'Activo', 0.00, 2, 2, 2),
('2026-10-12', NULL, 'Activo', 0.00, 3, 3, 3);

DESCRIBE biblioteca;
DESCRIBE empleado;
DESCRIBE libro;
DESCRIBE renta;

SELECT * FROM biblioteca;
SELECT * FROM empleado;
SELECT * FROM libro;
SELECT * FROM renta;
