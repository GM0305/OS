echo "Enter Filename:"
read filename
repeat=1
while [ "$repeat" -eq 1 ]
do
    echo -e "1.Create \n2.Add\n3.Search\n4.Delete\n5.Display\n6.Modify"
    echo "Enter Choice"
    read choice
    case $choice in
    1)
        echo "Creating file $filename:"
        touch "$filename"
        echo "file created Successfully"
    ;;
    2)
        if [ -f "$filename" ];
        then
        read text
        echo "$text">>"$filename"
        else
        echo "File not found"
        fi
    ;;
    3)
        if [ -f "$filename" ];
        then
        read pattern 
        grep -n "/$pattern" "$filename"
        else
        echo "File not found"
        fi
    ;;
    4)
    ;;
    5)
        cat "$filename"
    ;;
    6)
    ;;
    *)
    echo "Invalid"
    ;;
    esac

    echo "Do you want to continue(1/0)?"
    read repeat
done
echo "Exiting Program"