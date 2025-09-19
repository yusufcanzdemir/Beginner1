-- klinikfuller veritabanýný oluþturmak
CREATE DATABASE klinikfuller;
GO

-- klinikfuller veritabanýný kullanmak
USE klinikfuller;
GO 

CREATE TABLE Bolumler (
    BolumId INT PRIMARY KEY IDENTITY(1,1), 
	--birincil anahtar ve otomatik olarak birden baþlayýp birer birer artar
    BolumAdi NVARCHAR(50) NOT NULL,
    Aciklama NVARCHAR(255)
);
GO
CREATE TABLE Doktorlar (
    DoktorId INT PRIMARY KEY IDENTITY(1,1),
    BolumId INT,
    Ad NVARCHAR(50) NOT NULL,
    Soyad NVARCHAR(50) NOT NULL,
    Cinsiyet NVARCHAR(10) CHECK (Cinsiyet IN ('Kadýn', 'Erkek')),
    Telefon VARCHAR(20),
    KayitTarih DATETIME DEFAULT GETDATE(),
--Eðer deðer girilmez ise DEFAULT GETDATE() ile þuanki tarihi ver.
    FOREIGN KEY (BolumId) REFERENCES Bolumler(BolumId)
);
GO
CREATE TABLE Hastalar (
    HastaId INT PRIMARY KEY IDENTITY(1,1),
    TCKimlikNo VARCHAR(11) UNIQUE NOT NULL,
    Ad NVARCHAR(50) NOT NULL,
    Soyad NVARCHAR(50) NOT NULL,
    DogumTarihi DATE,
    Cinsiyet NVARCHAR(10) CHECK (Cinsiyet IN ('Kadýn', 'Erkek')),
    Telefon VARCHAR(20),
    KanGrubu VARCHAR(5)
);
GO
CREATE TABLE Odalar (
    OdaId INT PRIMARY KEY IDENTITY(1,1),
    HastaId INT,
    OdaTipi NVARCHAR(50),
    OdaFiyati DECIMAL(10, 2),
    FOREIGN KEY (HastaId) REFERENCES Hastalar(HastaId)
);
GO
CREATE TABLE LaboratuvarSonuclari (
    SonucId INT PRIMARY KEY IDENTITY(1,1),
    HastaId INT,
    DoktorId INT,
    Tarih DATETIME DEFAULT GETDATE(),
    TestFiyatý DECIMAL(10, 2),
    FOREIGN KEY (HastaId) REFERENCES Hastalar(HastaId),
    FOREIGN KEY (DoktorId) REFERENCES Doktorlar(DoktorId)
);
GO
CREATE TABLE Sigortalar (
    SigortaId INT PRIMARY KEY IDENTITY(1,1),
    OdemePayi DECIMAL(5, 2), 
	-- Yüzde olarak saklamak için (örneðin %10 için 10.00)
    Saglayici NVARCHAR(100)
);
GO
CREATE TABLE Faturalar (
    FaturaId INT PRIMARY KEY IDENTITY(1,1),
    HastaId INT,
    FaturaTarih DATETIME DEFAULT GETDATE(),
    IlacFiyati DECIMAL(10, 2) DEFAULT 0,
    TestFiyati DECIMAL(10, 2) DEFAULT 0,
    OdaFiyati DECIMAL(10, 2) DEFAULT 0,
    SigortaId INT,
    ToplamUcret DECIMAL(10, 2),
    OdemeSekli NVARCHAR(10) CHECK (OdemeSekli IN ('Nakit', 'IBAN', 'Kart')),
    FOREIGN KEY (HastaId) REFERENCES Hastalar(HastaId),
    FOREIGN KEY (SigortaId) REFERENCES Sigortalar(SigortaId)
);
GO
CREATE TABLE Ilaclar (
    IlacId INT PRIMARY KEY IDENTITY(1,1),
    IlacIsim NVARCHAR(100) NOT NULL,
    Sayi INT,
    Fiyat DECIMAL(10, 2)
);
GO
CREATE TABLE Receteler (
    ReceteId INT PRIMARY KEY IDENTITY(1,1),
    HastaId INT,
    DoktorId INT,
    IlacId INT,
    Tarih DATETIME DEFAULT GETDATE(),
    Dozaj NVARCHAR(50),
    FOREIGN KEY (HastaId) REFERENCES Hastalar(HastaId),
    FOREIGN KEY (DoktorId) REFERENCES Doktorlar(DoktorId),
    FOREIGN KEY (IlacId) REFERENCES Ilaclar(IlacId)
);
GO
CREATE TABLE Randevular (
    RandevuId INT PRIMARY KEY IDENTITY(1,1),
    HastaId INT,
    DoktorId INT,
    Tarih DATE NOT NULL,
    Saat TIME NOT NULL,
    FOREIGN KEY (HastaId) REFERENCES Hastalar(HastaId),
    FOREIGN KEY (DoktorId) REFERENCES Doktorlar(DoktorId)
);
GO
CREATE TABLE HastalikGecmisi (
    KayitId INT PRIMARY KEY IDENTITY(1,1),
    HastaId INT,
    KronikRahatsizlik NVARCHAR(255),
    Alerjiler NVARCHAR(255),
    FOREIGN KEY (HastaId) REFERENCES Hastalar(HastaId)
);
GO
