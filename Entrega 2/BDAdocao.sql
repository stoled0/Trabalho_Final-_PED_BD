drop database if exists sistAdocao;
create database sistAdocao;
use sistAdocao;

create table Pessoa(
	CPF varchar(11) not null primary key,/*ex: 12345678910 */
    nome_completo varchar(40) not null,
    email varchar (40),
    endereco text not null,
    telefone varchar(11));/*ex: 31912345678 */

create table Abrigo(
	ID int not null auto_increment primary key,
    nome varchar(40) not null,
    endereco text not null,
    telefone varchar(11) not null,/*ex: 31912345678 */
    email varchar(40) not null);

create table Feira(
	id_feira int not null primary key,
    local_feira text not null,
    data_feira date not null,
    hr_inicio varchar(5) not null, /*ex: 12:00 */
	hr_termino varchar(5) not null);/*ex: 12:00 */
    
create table Animal(
	registro int not null auto_increment primary key,
    sit_animal varchar(30) not null,
    cor varchar(10) not null,
    nome varchar(40) not null,
    porte varchar(10) not null,
    especie varchar(25) not null,
    raca varchar(25) not null,
    sexo varchar(10) not null,
    data_nasc_aprox varchar(7) not null,/*ex: 08/2025 */
	ID_Abrigo int,
    
    foreign key (ID_Abrigo) references Abrigo(ID) on delete set null);

create table Adocao(
	registro_Animal int not null primary key,
    CPF_Pessoa varchar(11) not null,
    data_adocao date not null,
    sit_adocao varchar(20) not null,
    
    foreign key (registro_Animal) references Animal(registro) on delete restrict,
    foreign key (CPF_Pessoa) references Pessoa(CPF) on delete restrict);

create table Participa(
	registro_Animal int not null,
    ID_feira int not null,
    conf_presenca varchar(10),
    
    primary key (registro_Animal, ID_feira),
    foreign key (registro_Animal) references Animal(registro) on delete restrict,
    foreign key (ID_feira) references Feira(ID_feira) on delete restrict);

create table Interesse(
	data_interesse date not null,
    registro_Animal int not null,
    CPF_Pessoa varchar(11) not null,
    sit_interesse varchar(10) not null,
	
    primary key(data_interesse, registro_Animal, CPF_Pessoa),
    foreign key (registro_Animal) references Animal(registro) on delete cascade,
    foreign key (CPF_Pessoa) references Pessoa(CPF) on delete cascade);
    

