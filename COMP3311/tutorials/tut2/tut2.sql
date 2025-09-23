-- Q13

CREATE TABLE Part {
    partNumber integer,
    colour varchar(20),
    primary key (partNumber)
}

CREATE TABLE Supplier {
    supplierName varchar(20),
    city varchar(20),
    primary key (supplierName)
}

CREATE TABLE Supplied {
    quantity integer,
    supplierName varchar(20),
    partNumber integer,
    foreign key (supplierName) REFERENCES Supplier(supplierName),
    foreign key (partNumber) REFERENCES Part(partNumber)
    primary key (supplierName, partNumber)
}