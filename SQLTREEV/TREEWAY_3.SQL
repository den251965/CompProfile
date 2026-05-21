SELECT 
a.NOM,
b.TYPE,
a.ASSETNUM,
Min(c.BEGIN_KM) as KMMIN,
(Min(c.BEGIN_KM*1000+c.BEGIN_M)-Min(c.BEGIN_KM)*1000) as MMIN,
Max(c.END_KM) as KMMAX,
(Max(c.END_KM*1000+c.END_M)-Max(c.END_KM*1000)) as MMAX

FROM 
way a
inner join SPR_WAY b on a.TYPE=b.ID 
inner join PODRGR c on a.SITEID=c.SITEID and a.UP_NOM=c.UP_NOM and a.NOM=c.PUT_NOM 

WHERE 
a.SITEID=:sit and 
a.UP_NOM=:upn 

group by 
a.NOM