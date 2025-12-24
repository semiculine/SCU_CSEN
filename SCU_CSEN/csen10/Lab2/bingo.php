<!DOCTYPE html>
<html>
<head>
	<title> Find Multiples of 3 - Colin Esperanza </title>
</head>
<body>
	<?php
		echo "This is a php script that finds multiples of 3!<br>";
	?>
	<?php
		for ($num = 1; $num <= 100; $num++) 
		{
			if ($num % 3 == 0)
			{
				echo $num . ": Bingo <br>";
			}
			elseif($num == 100)
			{
				echo "100: Boom! <br>";
			}
			else
			{
				echo $num . "<br>";
			}
		}
	?>
</body>
</html>

