SELECT * FROM Sales;
SELECT SUM(Revenue) FROM Sales WHERE Country = 'Serbia';
SELECT COUNT(*) FROM Sales WHERE Country = 'Germany';
SELECT AVG(Quantity) FROM Sales WHERE Country = 'USA' AND Year = '2024';
SELECT MIN(Revenue) FROM Sales WHERE Product = 'Tablet';
SELECT MAX(Quantity) FROM Sales WHERE Year = '2023' OR Country = 'Brazil';

-- 1) OR group under an AND
SELECT COUNT(*) 
  FROM Sales 
 WHERE (Country = 'USA' OR Country = 'Germany') 
   AND Year = '2024';

-- 2) Nested grouping mixing AND/OR
SELECT SUM(Revenue) 
  FROM Sales 
 WHERE (Country = 'Serbia' AND (Year = '2023' OR Year = '2024')) 
    OR (Product = 'Tablet' AND Revenue > 2000);

-- 3) More levels of nesting
SELECT AVG(Quantity) 
  FROM Sales 
 WHERE ((Year = '2023' OR Year = '2024') 
        AND (Country = 'USA' OR Country = 'Serbia')) 
   OR (Product = 'Laptop');