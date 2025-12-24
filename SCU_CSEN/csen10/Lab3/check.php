<?php
$guesswhat = rand(1,20);

$number1 = $_POST["number1"];
$number2 = $_POST["number2"];
$number3 = $_POST["number3"];
$number4 = $_POST["number4"];
$number5 = $_POST["number5"];

$guesses = array($number1, $number2, $number3, $number4, $number5);
$size = count($guesses);

for($i = 0; $i < $size; $i++)
{
	if($guesses[$i]==$guesswhat)
	{
		echo  "Correct!! <br>"; 
	}
	else
	{
		echo  " WRONG!!!! <br>";
	}
}

echo "The correct number is: " . $guesswhat;

?>

<form method="POST" action="guess.html">
	<input type="submit" value="Try again" />
</form>

