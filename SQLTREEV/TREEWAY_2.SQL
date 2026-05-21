SELECT 
UP_NOM, 
NAME 

FROM 
UP 

WHERE 
SITEID=:sit
and (TYPE=:typ or TYPE=:typ_1 or TYPE=:typ_2)

order by 
UP_NOM,
NAME