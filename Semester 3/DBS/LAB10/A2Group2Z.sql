--Kim Khoa Nguyen, 104574231,kknguyen8@myseneca.ca
--Elsa Koci, 148757230, ekoci2@myseneca.ca 

SET SERVEROUTPUT ON;

EXECUTE RESETA2DATA('B');

--question 1

create or replace PROCEDURE RESETA2DATA (tableFlag IN CHAR)
AS
    message VARCHAR2(255);
BEGIN
    IF tableFlag = 'P' THEN
        DELETE FROM PATIENTS;
        INSERT INTO PATIENTS
        SELECT * FROM dbs311_243zbb60.PATIENTS;
        message := 'Patient data has been reloaded';

    ELSIF tableFlag = 'I' THEN
        DELETE FROM INSURANCECO;
        INSERT INTO INSURANCECO
        SELECT * FROM dbs311_243zbb60.INSURANCECO;
        message := 'Insurance Company data has been reloaded';

    ELSIF tableFlag = 'B' THEN
        DELETE FROM PATIENTS;
        INSERT INTO PATIENTS
        SELECT * FROM dbs311_243zbb60.PATIENTS;

        DELETE FROM INSURANCECO;
        INSERT INTO INSURANCECO
        SELECT * FROM dbs311_243zbb60.INSURANCECO;

        message := 'Patient data has been reloaded'|| CHR(10) ||'Insurance Company data has been reloaded';

    ELSE
        message := 'NO TABLES RELOADED you entered ' || tableFlag || CHR(10) || 'ONLY ENTER I, P, OR B';
    END IF;

    IF tableFlag IN ('P', 'I', 'B') THEN
        COMMIT;
        message := message || CHR(10) || 'DATA RELOADED AND COMMIT DONE';
    END IF;

    DBMS_OUTPUT.PUT_LINE(message);

EXCEPTION
    WHEN OTHERS THEN
        ROLLBACK;
        DBMS_OUTPUT.PUT_LINE('An error occurred: ' || SQLERRM);
END;

--end question 1

SELECT * FROM INSURANCECO where INSNUM = 999;

EXECUTE INSADJUSTMENT(666,'D',16);

--question 2
create or replace PROCEDURE INSADJUSTMENT(
    insNumB IN NUMBER,
    adjType IN CHAR,
    rate IN NUMBER
)
AS
    currentPayout NUMBER;
    newPayout NUMBER;
    insureName VARCHAR2(255);
BEGIN
    BEGIN
        SELECT MAXPAYOUT, INSURENAME
        INTO currentPayout, insureName
        FROM INSURANCECO
        WHERE INSNUM = insNumB;
    EXCEPTION
        WHEN TOO_MANY_ROWS THEN
            RAISE_APPLICATION_ERROR(-20004, 'Multiple entries found for insurance company number ' || insNumB || '. Please correct the data.');
        WHEN NO_DATA_FOUND THEN
            RAISE_APPLICATION_ERROR(-20005, 'Invalid insurance company number #' || insNumB || ' not found');
    END;

    IF adjType = 'I' THEN
        IF rate > 15 THEN
            RAISE_APPLICATION_ERROR(-20001, 'Rate increase cannot exceed 15%. No changes applied.');
        END IF;
        newPayout := currentPayout * (1 + rate / 100);
        DBMS_OUTPUT.PUT_LINE('Insurance Co. ' || insureName || ' ' || rate || '% Rate increase');

    ELSIF adjType = 'D' THEN
        IF rate > 29 THEN
            RAISE_APPLICATION_ERROR(-20002, 'Rate decrease cannot exceed 29%. No changes applied.');
        END IF;
        newPayout := currentPayout * (1 - rate / 100);
        DBMS_OUTPUT.PUT_LINE('Insurance Co. ' || insureName || ' ' || rate || '% Rate decrease');

    ELSE
        RAISE_APPLICATION_ERROR('Invalid adjustment type. Use "I" for increase or "D" for decrease.', -20003);
    END IF;

    UPDATE INSURANCECO
    SET MAXPAYOUT = newPayout
    WHERE INSNUM = insNumB;
    COMMIT;

    DBMS_OUTPUT.PUT_LINE('1 Company row updated');
EXCEPTION
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE(SQLERRM);
END;

--end question 2

EXECUTE PATIENTQRY(45000, 55000);

--question 3
create or replace PROCEDURE PATIENTQRY(
    lowerLimit IN NUMBER,
    upperLimit IN NUMBER
)
AS
    CURSOR patient_cursor IS
        SELECT p.FIRSTNAME, p.LASTNAME, p.CHARGE, i.INSURENAME, i.INSPHONE
        FROM PATIENTS p
        JOIN INSURANCECO i
        ON p.PINSURNUM = i.INSNUM
        WHERE p.CHARGE BETWEEN lowerLimit AND upperLimit;
    
    patient_record patient_cursor%ROWTYPE;
    row_count NUMBER := 0;
BEGIN
    DBMS_OUTPUT.PUT_LINE('P  A  T  I  E  N  T  S    C  H  A  R  G  E  D    B  E  T  W  E  E  N    $' || lowerLimit || '    A  N  D    $' || upperLimit);

    OPEN patient_cursor;
    
    LOOP
        FETCH patient_cursor INTO patient_record;
        EXIT WHEN patient_cursor%NOTFOUND;

        DBMS_OUTPUT.PUT_LINE(patient_record.FIRSTNAME || ' ' || patient_record.LASTNAME || 
                             ' Charge: $' || TO_CHAR(patient_record.CHARGE, '99,999.00') || 
                             ' insured by ' || patient_record.INSURENAME || 
                             ' Phone: ' || patient_record.INSPHONE);
        
        row_count := row_count + 1;
    END LOOP;

    CLOSE patient_cursor;

    DBMS_OUTPUT.PUT_LINE(row_count || ' rows returned');
EXCEPTION
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('An error occurred: ' || SQLERRM);
END;

--end question 3

SELECT FIRSTNAME, LASTNAME, CHARGE, INSUREPAYS, 
       PERCENTPAID(CHARGE, INSUREPAYS) AS "PERCENTPAID"
FROM PATIENTS
ORDER BY PERCENTPAID(CHARGE, INSUREPAYS) DESC;

--question 4
create or replace FUNCTION PERCENTPAID(
    charge IN NUMBER,
    insurepays IN NUMBER
) 
RETURN NUMBER
AS
    percent_paid NUMBER;
BEGIN
    IF charge = 0 THEN
        RETURN 0;
    ELSIF insurepays IS NULL THEN
        RETURN 0;
    ELSE
        percent_paid := (insurepays / charge) * 100;
        RETURN ROUND(percent_paid, 0);
    END IF;
EXCEPTION
    WHEN OTHERS THEN
        RETURN NULL;
END;

--end question 4

EXECUTE INSURANCE_PAYS (666,70, 'Y',7);

--question 5
create or replace PROCEDURE INSURANCE_PAYS(
    insNumb IN NUMBER,
    percentCharge IN NUMBER,
    applyDiscount IN CHAR,
    discountPercent IN NUMBER 
)
AS
    updated_count NUMBER := 0; 
    message VARCHAR2(255);
    companyname VARCHAR2(255);   
    owe NUMBER := 0;
BEGIN
    IF applyDiscount = 'Y' THEN
        UPDATE PATIENTS
        SET CHARGE = CHARGE - (CHARGE * discountPercent / 100)
        WHERE PINSURNUM = insNumb AND SMOKER = 'N';

        SELECT insurename
        INTO companyname
        FROM insuranceco
        WHERE insnum = insNumb;

        message := 'Charge reduced by ' || discountPercent || 
                   '% for non-smokers insured by ' || companyname;
        DBMS_OUTPUT.PUT_LINE(message);
        DBMS_OUTPUT.PUT_LINE('Insurance Co. ' || companyname || ' ' || percentCharge || '% Rate Applied');
    END IF;

    UPDATE PATIENTS
    SET INSUREPAYS = ROUND((CHARGE * percentCharge / 100), 0)
    WHERE PINSURNUM = insNumb;

    SELECT COUNT(*) INTO updated_count
    FROM PATIENTS
    WHERE PINSURNUM = insNumb;

    DBMS_OUTPUT.PUT_LINE(updated_count || ' Patient(s) updated');

    FOR rec IN (
        SELECT PATIENTID, FIRSTNAME, LASTNAME, CHARGE, INSUREPAYS
        FROM PATIENTS
        WHERE PINSURNUM = insNumb
        ORDER BY CHARGE DESC
    ) LOOP
        owe := rec.CHARGE - rec.INSUREPAYS;
        DBMS_OUTPUT.PUT_LINE('#' || rec.PATIENTID || ' ' || rec.FIRSTNAME || ' ' || rec.LASTNAME ||
                             ' now owes ' || owe);
    END LOOP;
    COMMIT;

EXCEPTION
    WHEN OTHERS THEN
        ROLLBACK;
        DBMS_OUTPUT.PUT_LINE('An error occurred: ' || SQLERRM);
END;

--end question 5

DROP TABLE AUDITINS;

CREATE TABLE AUDITINS (
    AUDIT_ID NUMBER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    TABLE_NAME VARCHAR2(50),
    TRANSACTION_NAME VARCHAR2(10),
    BY_USER VARCHAR2(30),
    TRANSACTION_DATE VARCHAR2(10),
    INSNUM NUMBER,
    INSURENAME VARCHAR2(100),
    INSPHONE VARCHAR2(15),
    BEFORE_MAXPAYOUT NUMBER,
    AFTER_MAXPAYOUT NUMBER
);

EXECUTE INSADJUSTMENT (999, 'I',14);
EXECUTE RESETA2DATA ('B');
SELECT * FROM AUDITINS;

--question 6
create or replace TRIGGER trg_audit_insuranceco
AFTER UPDATE OR DELETE
ON INSURANCECO
FOR EACH ROW
BEGIN
    IF UPDATING THEN
        INSERT INTO AUDITINS (
            TABLE_NAME, TRANSACTION_NAME, BY_USER, TRANSACTION_DATE, 
            INSNUM, INSURENAME, INSPHONE, BEFORE_MAXPAYOUT, AFTER_MAXPAYOUT
        )
        VALUES (
            'INSURANCECO', 'UPDATE', USER, TO_CHAR(SYSDATE, 'YY-MM-DD'),
            :OLD.INSNUM, :OLD.INSURENAME, :OLD.INSPHONE, :OLD.MAXPAYOUT, :NEW.MAXPAYOUT
        );
    END IF;

    IF DELETING THEN
        INSERT INTO AUDITINS (
            TABLE_NAME, TRANSACTION_NAME, BY_USER, TRANSACTION_DATE, 
            INSNUM, INSURENAME, INSPHONE, BEFORE_MAXPAYOUT, AFTER_MAXPAYOUT
        )
        VALUES (
            'INSURANCECO', 'DELETE', USER, TO_CHAR(SYSDATE, 'YY-MM-DD'),
            :OLD.INSNUM, :OLD.INSURENAME, :OLD.INSPHONE, :OLD.MAXPAYOUT, NULL
        );
    END IF;
END;

--end question 6

ROLLBACK;