USE klinikfuller;
GO 

INSERT INTO Bolumler (BolumAdi, Aciklama) VALUES
('Kardiyoloji', 'Kalp ve damar hastalıkları'),
('Dahiliye', 'İç hastalıkları'),
('Ortopedi', 'Kas ve iskelet sistemi hastalıkları'),
('Nöroloji', 'Sinir sistemi hastalıkları'),
('Göz Hastalıkları', 'Göz ve görme sorunları'),
('Çocuk Sağlığı ve Hastalıkları', 'Bebek, çocuk ve ergen sağlığı');

INSERT INTO Doktorlar (BolumId, Ad, Soyad, Cinsiyet, Telefon) VALUES
(1, 'Ayşe', 'Yılmaztürk', 'Kadın', '5551112233'),
(1, 'Mehmet', 'İnce', 'Erkek', '5554445566'),
(2, 'Zeynep', 'Alev', 'Kadın', '5557778899'),
(2, 'Ali', 'Özdemir', 'Erkek', '5553332211'),
(3, 'Fatma', 'Türk', 'Kadın', '5556669988'),
(3, 'Can', 'Bartu', 'Erkek', '5559998877'),
(4, 'Elif', 'Dal', 'Kadın', '5552221144'),
(5, 'Burak', 'Demir', 'Erkek', '5558887766'),
(6, 'Deniz', 'Yılmaz', 'Kadın', '5551119922');

INSERT INTO Hastalar (TCKimlikNo, Ad, Soyad, DogumTarihi, Cinsiyet, Telefon, KanGrubu) VALUES
('11111111111', 'Ahmet', 'Şaşmaz', '1980-05-15', 'Erkek', '5012345678', 'A+'),
('22222222222', 'Selin', 'Çalışkan', '1992-11-20', 'Kadın', '5059876543', 'B-'),
('33333333333', 'İlhan', 'Mansız', '1975-08-10', 'Erkek', '5321122334', 'AB+'),
('44444444444', 'Pınar', 'Denizaltı', '1988-07-25', 'Kadın', '5468794561', 'O-'),
('55555555555', 'Okan', 'Dağtekin', '2000-01-05', 'Erkek', '5392587419', 'A-'),
('66666666666', 'Gizem', 'Ceylan', '1965-09-30', 'Kadın', '5071478523', 'B+'),
('77777777777', 'Murat', 'Gönül', '1995-06-12', 'Erkek', '5536987412', 'O+');

INSERT INTO Odalar (HastaId, OdaTipi, OdaFiyati) VALUES
(1, 'Standart', 150.00),
(2, 'Lüks', 250.00),
(3, 'Standart', 160.00),
(4, 'Vip', 350.00),
(5, 'Standart', 140.00),
(NULL, 'Boş', 100.00),
(NULL, 'Boş', 110.00);

INSERT INTO LaboratuvarSonuclari (HastaId, DoktorId, Tarih, TestFiyatı) VALUES
(1, 1, '2025-05-03 10:00:00', 50.00),
(2, 3, '2025-05-02 14:30:00', 75.00),
(3, 2, '2025-05-03 09:15:00', 60.00),
(4, 5, '2025-05-01 11:45:00', 100.00),
(1, 2, '2025-05-03 16:00:00', 40.00),
(5, 8, '2025-04-30 13:00:00', 80.00);

INSERT INTO Sigortalar (OdemePayi, Saglayici) VALUES
(0.80, 'SGK'),
(0.60, 'Özel A'),
(0.90, 'Özel B'),
(0.50, 'Devlet Destekli');

INSERT INTO Faturalar (HastaId, FaturaTarih, IlacFiyati, TestFiyati, OdaFiyati, SigortaId, ToplamUcret, OdemeSekli) VALUES
(1, '2025-05-03 17:00:00', 35.50, 50.00, 150.00, 1, 235.50 * (1 - 0.80), 'Nakit'),
(2, '2025-05-02 18:00:00', 70.20, 75.00, 250.00, 2, 395.20 * (1 - 0.60), 'Kart'),
(3, '2025-05-03 11:00:00', 15.80, 60.00, 160.00, 1, 235.80 * (1 - 0.80), 'IBAN'),
(4, '2025-05-01 15:00:00', 120.00, 100.00, 350.00, 3, 570.00 * (1 - 0.90), 'Nakit'),
(5, '2025-04-30 16:30:00', 22.90, 80.00, 140.00, 2, 242.90 * (1 - 0.60), 'Kart');

INSERT INTO Ilaclar (IlacIsim, Sayi, Fiyat) VALUES
('Paracetamol', 100, 12.50),
('Amoksisilin', 50, 25.75),
('İbuprofen', 80, 18.90),
('Loratadin', 120, 9.50),
('Aspirin', 200, 5.20),
('Vitamin C', 150, 7.80);

INSERT INTO Receteler (HastaId, DoktorId, IlacId, Tarih, Dozaj) VALUES
(1, 1, 1, '2025-05-03 10:15:00', '500mg 2x1'),
(2, 3, 2, '2025-05-02 14:45:00', '1g 3x1'),
(3, 2, 3, '2025-05-03 09:30:00', '400mg 1x1'),
(4, 5, 4, '2025-05-01 12:00:00', '10mg 1x1'),
(1, 2, 5, '2025-05-03 16:15:00', 'Günde 1 kez'),
(5, 8, 1, '2025-04-30 13:15:00', '500mg 1x1');

INSERT INTO Randevular (HastaId, DoktorId, Tarih, Saat) VALUES
(1, 1, '2025-05-05', '11:00'),
(2, 3, '2025-05-06', '15:30'),
(3, 2, '2025-05-05', '09:45'),
(4, 5, '2025-05-07', '13:15'),
(1, 2, '2025-05-06', '16:45'),
(5, 8, '2025-05-04', '10:30'),
(6, 9, '2025-05-05', '14:00');

INSERT INTO HastalikGecmisi (HastaId, KronikRahatsizlik, Alerjiler) VALUES
(1, NULL, 'Polen'),
(2, 'Astım', NULL),
(3, NULL, 'Toz'),
(4, 'Hipertansiyon', 'Penisilin'),
(5, NULL, NULL),
(6, 'Migren', NULL),
(7, 'Diyabet', NULL);
