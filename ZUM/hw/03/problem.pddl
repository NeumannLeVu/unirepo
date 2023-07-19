(define (problem path1)

    (:domain 
        Fifteen-Puzzle   
    )
    
    (:objects
        field_1 field_2 field_3 field_4 field_5 field_6 field_7 field_8 field_9
        puzzle_1 puzzle_2 puzzle_3 puzzle_4 puzzle_5 puzzle_6 puzzle_7 puzzle_8
    )
    
    (:init
        ; generate field
        (edge field_1 field_2) (edge field_2 field_1)
        (edge field_1 field_4) (edge field_4 field_1)
        (edge field_2 field_3) (edge field_3 field_2)
        (edge field_2 field_5) (edge field_5 field_2)
        (edge field_3 field_6) (edge field_6 field_3)
        (edge field_4 field_5) (edge field_5 field_4)
        (edge field_5 field_6) (edge field_6 field_5)
        (edge field_5 field_8) (edge field_8 field_5)
        (edge field_4 field_7) (edge field_7 field_4)
        (edge field_6 field_9) (edge field_9 field_6)
        (edge field_7 field_8) (edge field_8 field_7)
        (edge field_8 field_9) (edge field_9 field_8)
        
        ; 2*2
        ; (edge field_1 field_2) (edge field_2 field_1)
        ; (edge field_1 field_3) (edge field_3 field_1)
        ; (edge field_3 field_4) (edge field_4 field_3)
        ; (edge field_4 field_2) (edge field_2 field_4)
        

        ; generate puzzle on field
        (on puzzle_1 field_2)
        (on puzzle_2 field_3)
        (on puzzle_3 field_4)
        (on puzzle_4 field_5)
        (on puzzle_5 field_6)
        (on puzzle_6 field_7)
        (on puzzle_7 field_8)
        (on puzzle_8 field_9)
        (free field_1)
        
        ; 2*2
        ; (on puzzle_1 field_3)
        ; (on puzzle_2 field_1)
        ; (on puzzle_3 field_4)
        ; (free field_2)
    )
    
    (:goal
        (and 
            (on puzzle_1 field_1)
            (on puzzle_2 field_2)
            (on puzzle_3 field_3)
            (on puzzle_4 field_4)
            (on puzzle_5 field_5)
            (on puzzle_6 field_6)
            (on puzzle_7 field_7)
            (on puzzle_8 field_8)
            ; (free field_9)
            
            ; 2*2
            ; (on puzzle_1 field_1)
            ; (on puzzle_2 field_2)
            ; (on puzzle_3 field_3)
        )
    )
)