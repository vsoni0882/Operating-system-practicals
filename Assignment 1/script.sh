#!/bin/sh

while true
do
    echo "------------------------------"
    echo "       STUDENT RECORD MENU"
    echo "------------------------------"
    echo "1. Add a record"
    echo "2. Display all records"
    echo "3. Search a record"
    echo "4. Delete a record"
    echo "5. Modify a record"
    echo "6. Exit"
    echo "------------------------------"
    echo -n "Enter your choice [1-6]: "
    read ch

    case $ch in
        1)
            echo "Enter Sr. No:"
            read sr
            echo "Enter Name:"
            read name
            echo "Enter Mobile No:"
            read mo
            echo "$sr | $name | $mo" >> record.txt
            echo "Record added successfully."
            ;;
        2)
            echo "All Records:"
            if [ -s record.txt ]; then
                column -t -s '|' record.txt
            else
                echo "No records found."
            fi
            ;;
        3)
            echo "Enter name or Sr. No to search:"
            read search_term
            grep -i "$search_term" record.txt || echo "Record not found."
            ;;
        4)
            echo "Enter Sr. No to delete:"
            read del_sr
            grep -v "^$del_sr" record.txt > temp.txt && mv temp.txt record.txt
            echo "Record deleted if it existed."
            ;;
        5)
            echo "Enter Sr. No to modify:"
            read mod_sr
            grep -v "^$mod_sr" record.txt > temp.txt
            echo "Enter new Name:"
            read new_name
            echo "Enter new Mobile No:"
            read new_mo
            echo "$mod_sr | $new_name | $new_mo" >> temp.txt
            mv temp.txt record.txt
            echo "Record modified."
            ;;
        6)
            echo "Exiting program."
            break
            ;;
        *)
            echo "Invalid choice. Try again."
            ;;
    esac

    echo ""
done
 
