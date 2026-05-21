SELECT 
DISTINCT(CASE WHEN TYPE=1 THEN 0 ELSE 1 END) as TYPE
 
FROM 
WAY
                     
WHERE 
SITEID=:sit 

order by 
TYPE