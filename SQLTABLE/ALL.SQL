SELECT
    ID,
    SITEID,
    UP_NOM,
    PUT_NOM,
    TYPEWAY,
    CONGRESSNAME,
    DIRPATH,
    KM_BEGIN,
    M_BEGIN,
    KM_END,
    M_END,
    DATETIMEEND
FROM
    FILES
WHERE
    VALID = 1
ORDER BY
    SITEID,
    UP_NOM,
    PUT_NOM,
    DATETIMEEND