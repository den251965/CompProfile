SELECT
a.KM,
a.BEGIN_M,
a.END_M,
a.LENGT

FROM 
KM a

WHERE 
a.SITEID = :sit AND 
a.UP_NOM = :naim AND 
a.PUT_NOM = :put

ORDER by
a.KM