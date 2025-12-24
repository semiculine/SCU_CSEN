<?php
	// Name: Colin Esperanza, CSEN 10 Lab 4, Heafey Rm 203, 5:15-8:00pm
	//* Gathers user's 5 submitted guesses and stores them into $guesses        array *//
	$guesses = array();

        for($i = 0;$i < 5;$i++)
	{
        	$guesses[$i] = $_POST["number".$i];
	}

	// Output the player's guesses
        echo "The numbers you submitted were: ";
        for($i = 0;$i < 5;$i++)
        {
                echo $guesses[$i] . " ";
        }
        echo "<br>";


	// Generates 5 random numbers and stores them into $rand_nums array
	$rand_nums = array(0,0,0,0,0);
	for($i = 0;$i < 5;$i++)
	{	 
		$rand_nums[$i] = rand(1,20);
		// Check that random numbers are not repeated twice
		for($j = 0;$j < $i;$j++)
		{	
			if($rand_nums[$j]==$rand_nums[$i])
			{
				$i--;
				break;
			}	
		}
	}

	// Output the random numbers generated
        echo "The random numbers were: ";
        for($i = 0; $i < 5; $i++)
        {
                echo $rand_nums[$i] . " ";
        }
        echo "<br>";

	$cnt = 0; // Counter for number of matches

	// Checks guesses values
	for($i = 0;$i < 5;$i++)
	{
		// Check matches between guess and random number values 
		for($j = 0;$j < 5;$j++)
		{	
			// Increase count by 1
			if($guesses[$i] == $rand_nums[$j])
			{		
				$cnt++;
			}
		}	
	}
	echo "You got " . $cnt . " matches!";

?>

<form method="POST" action="guess.html">
	<input type="submit" value="Try again"/>
</form>
