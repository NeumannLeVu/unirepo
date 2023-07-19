(define (domain Fifteen-Puzzle)
    
    (:predicates
        (on ?puzzle ?field)
        (edge ?field1 ?field2)
        (free ?field)
    )
    
    (:action move
        :parameters
            (
             ?puzzle
             ?from
             ?to
             )

        :precondition 
            (and
                (on ?puzzle ?from)
                (edge ?from ?to)
                (free ?to)
            )
        :effect 
            (and 
                (on ?puzzle ?to)
                (free ?from)
                (not (free ?to))
                (not (on ?puzzle ?from))
            )
    )
)