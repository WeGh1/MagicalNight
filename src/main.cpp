// Magical Night: animated scene for my sister's wedding anniversary
#include<SFML/Graphics.hpp>//include SFML/Graphics
#include<iostream>
#include<cstddef> //size_t 
#include<vector>
#include<ctime> // std::time(nullptr)
#include<cstdlib> // std::rand(), std::srand()
#include<cmath> 


sf::VertexArray GanzBerg(sf::PrimitiveType::Triangles, 27);
sf::VertexArray MountainRange(sf::PrimitiveType::TriangleStrip, 24); // 156 - 190
//Create //
sf::CircleShape CreateCircle(float radius, int points, sf::Vector2f position, sf::Color color) 
{
	sf::CircleShape circle(radius, points);
	circle.setPosition(position);
	circle.setFillColor(color);
	return circle;
}

struct Petal
{
	sf::CircleShape circleShape;
	sf::Vector2f speed;
	sf::Vector2f StartPosition;
};

void updatePetal(Petal& petal, float deltaTime) {
	petal.circleShape.move(petal.speed * deltaTime);
	if (petal.circleShape.getPosition().y > 208.f) {
		petal.circleShape.setPosition(petal.StartPosition);
	}
}

struct Star {
	sf::CircleShape circleShape;
	
	float BaseRadius;
	float pulseSpeed;
	float pulseAmount;
	sf::CircleShape CirclePulse;
	float BasePulseRadius;
	float PulseAmountRadius;
	float phase;
};

std::vector<Star> CreateStars(int starCount, float radius, int points, sf::Color color, float pulseSpeed, float pulseAmount, float centerPulseRadius, float pulseAmountRadius)
{
	std::vector<Star> stars;
	for (int i = 0; i < starCount; i++) {
		float positionX = 0.f;
		float positionY = 0.f;
		float phase = std::rand() % 629 / 100.f;

		if (i < 20) {
			positionX = 20.f + static_cast<float>(i) * 20.f;
			positionY = 20.f + static_cast<float>(i % 2) * 30.f;
		}
		else {
			positionX = 20.f + static_cast<float>(std::rand() % 460);
			positionY = 20.f + static_cast<float>(std::rand() % 120);
		}

		sf::CircleShape starShape = CreateCircle(radius, points, { positionX, positionY }, color);
		sf::CircleShape pulseShape = CreateCircle(radius, points, { positionX - radius, positionY - radius }, color);
		Star star = {
			starShape,
			radius,
			pulseSpeed,
			pulseAmount,
			CreateCircle(centerPulseRadius, 33,{ positionX - radius, positionY - radius }, sf::Color(255,255,255, 23)),
			centerPulseRadius,
			pulseAmountRadius,
			phase
		};
		stars.push_back(star);
	}
	return stars;
}


int main() {
	

	sf::RenderWindow window
	(
		sf::VideoMode
		({ 960, 540 }),
		"Magical Night"
	);

	sf::RenderTexture scene({ 480, 270 });

	// way to Display the rendered texture inside our game window
	sf::Sprite sceneSprite ( scene.getTexture() );

	sceneSprite.setScale({ 2.f, 2.f });
	scene.setSmooth(false);

	std::vector<Petal> petals;
	//std::vector<Star> stars;

	//for (int i = 0; i < 20; i++) {
	//	float positionX = 20.f + static_cast<float>(i) * 20.f;
	//	float positionY = 20.f + static_cast<float>(i % 2) * 30.f;
	//	Star star;
	//		star.circleShape = CreateCircle(1.5f, 4, { positionX, positionY }, sf::Color::White);
	//		star.BaseRadius = 1.5f;
	//		star.pulseSpeed = 2.0f;
	//	star.pulseAmount = 0.5f;
	//		star.CirclePulse = CreateCircle(3.0f, 33, { positionX - 1.5f, positionY - 1.5f }, sf::Color(255, 255, 255, 23));
	//		star.BasePulseRadius = star.CirclePulse.getRadius();
	//		star.PulseAmountRadius = 1.0f;
	//	stars.push_back(star);
	//}

//Seed real time
	std::srand(static_cast<unsigned int>(std::time(NULL)));

	std::vector<Star> stars = CreateStars(100, 1.5f, 4, sf::Color::White, 2.0f, 0.5f, 2.5f, 1.0f);

	//for (int i = 0; i < 80; i++) {
	//	float PositionX = 20.f + static_cast<float>(std::rand() % 460);
	//	float PositionY = 20.f + static_cast<float>(std::rand() % 120);
	//	Star star = {
	//		CreateCircle(1.5f, 4,{ PositionX, PositionY }, sf::Color::White),
	//		1.5f,
	//		2.0f,
	//		0.5f,
	//		CreateCircle(3.0f, 33,{ PositionX - 1.5f, PositionY - 1.5f }, sf::Color(255, 255, 255, 23)),
	//		3.0f,
	//		1.0f
	//	};
	//	stars.push_back(star);
	//	
//	}
	
	for (int i = 0; i < 3; i++) {
		float positionX = 85.f + static_cast<float> (i) * 40.f;
		Petal petal = { 
			CreateCircle(2.f, 5,{ positionX, 160.f }, sf::Color::Magenta),
			sf::Vector2f(0.f, 10.f + static_cast<float> (std::rand() % 21)),
			sf::Vector2f(positionX, 160.f)
		};
			petals.push_back(petal);
		}

	for (int i = 0; i < 4; i++) {
		float positionX = 95.f + static_cast<float>(i) * 20.f;
		float positionY = 140.f;
		Petal petal = {
			CreateCircle(2.f, 5,{ positionX, positionY }, sf::Color::Magenta),
			sf::Vector2f(0.f, 10.f + static_cast<float>(std::rand() % 21 )),
			sf::Vector2f(positionX, positionY)
		};
		petals.push_back(petal);
	}
	for (int i = 0; i < 4; i++) {
		
			if (i < 2){
				float LeftPositionX = 85.f + static_cast<float>(i);
				float PositionOneY = 140 + static_cast<float>(i) * 20.f;
				Petal petal = {
				CreateCircle(2.f, 5,{ LeftPositionX, PositionOneY }, sf::Color::Magenta),
				sf::Vector2f(-4.f, 10.f),
				sf::Vector2f(LeftPositionX, PositionOneY)
			};
			
		petals.push_back(petal);
		}
			else {
				float RightPositionX = 160.f + static_cast<float>(i - 2);
				float PositionTwoY = 140 + static_cast<float>(i - 2) *20.f;
					Petal petal = {
						CreateCircle(2.f, 5,{ RightPositionX, PositionTwoY }, sf::Color::Magenta),
						sf::Vector2f(5.f, 10.f),
						sf::Vector2f(RightPositionX, PositionTwoY)
					};
					petals.push_back(petal);
		}
	}
	


	for (std::size_t j = 0; j < GanzBerg.getVertexCount(); j++) {
		float xvertexoffset = static_cast<float>(j / 3) * 60.f;
		if (j % 3 == 0) {
			GanzBerg[j].position = { -30.f + xvertexoffset, 240.f };
			GanzBerg[j].color = sf::Color(25, 45, 40);
		}
		else if (j % 3 == 1) {
			GanzBerg[j].position = { 40.f + xvertexoffset, 120.f };
			GanzBerg[j].color = sf::Color(65, 90, 75);
		}
		else {
			GanzBerg[j].position = { 90.f + xvertexoffset, 240.f };
			GanzBerg[j].color = sf::Color(20, 40, 55);
		}
	}
	//Create Vector of BlossomShapes
	std::vector<sf::CircleShape> BlossomShapes{};

	//Create Moon
	sf::CircleShape moon = CreateCircle(17.5f, 180, { 420.f, 30.f }, sf::Color(225, 240, 190));
	BlossomShapes.push_back(moon);

	//Create Halb Moon
	sf::CircleShape halbmoon = CreateCircle(17.5f, 100, { 430.f, 25.f }, sf::Color(15, 20, 45));
	BlossomShapes.push_back(halbmoon);


	//Create Ground
	sf::RectangleShape ground ({ 480.f, 60.f });

	ground.setPosition({ 0.f, 210.f });
	ground.setFillColor(sf::Color(20.f, 35.f, 45.f));							 

	//TriangleStrip
	MountainRange[0].position = { -20.f, 240.f };
	MountainRange[1].position = { -20.f, 250.f };

	MountainRange[2].position = { 50.f, 120.f };
	MountainRange[3].position = { 50.f, 260.f };

	MountainRange[4].position = { 100.f, 200.f };
	MountainRange[5].position = { 100.f, 260.f };

	MountainRange[6].position = { 125.f, 200.f };
	MountainRange[7].position = { 125.f, 260.f };

	MountainRange[8].position = { 200.f, 85.f };
	MountainRange[9].position = { 200.f, 250.f };

	MountainRange[10].position = { 215.f, 120.f };
	MountainRange[11].position = { 215.f, 260.f };

	MountainRange[12].position = { 260.f, 155.f };
	MountainRange[13].position = { 260.f, 260.f };

	MountainRange[14].position = { 310.f, 65.f };
	MountainRange[15].position = { 310.f, 260.f };

	MountainRange[16].position = { 365.f, 140.f };
	MountainRange[17].position = { 365.f, 260.f };

	MountainRange[18].position = { 415.f, 85.f };
	MountainRange[19].position = { 415.f, 260.f };

	MountainRange[20].position = { 455.f, 130.f };
	MountainRange[21].position = { 455.f, 260.f };

	MountainRange[22].position = { 480.f, 95.f };
	MountainRange[23].position = { 480.f, 260.f };
	for (std::size_t i = 0; i < MountainRange.getVertexCount(); i++)
	{
		if (i % 2 == 0)
		{
			MountainRange[i].color = sf::Color(35, 90, 75);
		} 
		else
		{
			MountainRange[i].color = sf::Color(25, 45, 40);
		}
	}

	//Create (treeTrunk)
	sf::RectangleShape treeTrunk({ 12.f, 65.f });
	treeTrunk.setPosition({ 120.f, 145.f });
	treeTrunk.setFillColor(sf::Color(75, 48, 55));
	
	//sf::CircleShape BlossomGeneral(35.5f, 100);
	//BlossomGeneral.setPosition({ 88.f,100.f });
	//BlossomGeneral.setFillColor(sf::Color(225, 100, 155));
	//Create Blossom
	sf::CircleShape BlossomGeneral = 
		CreateCircle(35.5f, 100,
					{88.f , 100.f},
				sf::Color(225, 100, 155));
	BlossomShapes.push_back(BlossomGeneral);
	

	sf::CircleShape BlossomOne = CreateCircle(22.5f, 100, { 82.5f, 90.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomOne);
	

	sf::CircleShape BlossomTwo = CreateCircle(22.5f, 100, { 125.f, 90.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomTwo);


	sf::CircleShape BlossomTree = CreateCircle(22.5f, 100, { 80.f, 135.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomTree);


	sf::CircleShape BlossomFear = CreateCircle(22.5f, 100, { 125.f, 135.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomFear);


	sf::CircleShape SmallBlossomOne = CreateCircle(12.5f, 100, { 75.f,120.f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(SmallBlossomOne);


	sf::CircleShape SmallBlossomTwo = CreateCircle(12.5f, 100, { 150.f,122.5f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(SmallBlossomTwo);


	sf::CircleShape SmallBlossomTree = CreateCircle(12.5f, 100, { 114.f, 87.5f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(SmallBlossomTree);


	sf::CircleShape BlossomLightOne = CreateCircle(9.f, 100,{92.5f, 97.5f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(BlossomLightOne);


	sf::CircleShape	BlossomLightTwo = CreateCircle(9.f, 100, { 140.f, 122.5f }, sf::Color(255, 215, 230));
	BlossomShapes.push_back(BlossomLightTwo);

	sf::CircleShape	BlossomLightTree = CreateCircle(9.f, 100, { 113.f, 160.5f }, sf::Color(255, 175, 205));
	BlossomShapes.push_back(BlossomLightTree);

	sf::RectangleShape branchLeft({ 6.f, 42.5f });
	branchLeft.setOrigin({ 6.f, 85.f });
	branchLeft.setPosition({ 126.f, 195.f });
	branchLeft.setRotation(sf::degrees(35.f));
	branchLeft.setFillColor(sf::Color(95, 55, 65));

	// 
	sf::RectangleShape branchRight({ 6.f, 42.5f });
	branchRight.setOrigin({ 6.f, 85.f });
	branchRight.setPosition({ 126.f, 195.f });
	branchRight.setRotation(sf::degrees(-35.f));
	branchRight.setFillColor(sf::Color(95, 55, 65));

	sf::Clock clock;
	while (window.isOpen()) {

		sf::Time time = clock.restart(); // use for frame time calculation To prevent the petal from shifting, we reset the time value.
		float sec = time.asSeconds(); 
		static float totalTime = 0.f;
		totalTime += sec; // we are gathering the elapsed time before the restart
		
		for (auto& star : stars) {
			
			float fase = std::rand() % 628 / 100.f; // random phase between 0 and 2π 

			float pulse = std::sin(totalTime * star.pulseSpeed + star.phase);

			float radius = star.BaseRadius + pulse * star.pulseAmount;

			star.circleShape.setRadius(radius);

			//float PulseRadius = star.BasePulseRadius + pulse * star.PulseAmountRadius;
			//star.CirclePulse.setRadius(PulseRadius);
			float PulseUnit = 60.f + pulse * 25.f;
			star.CirclePulse.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(PulseUnit)));
		}

		for (auto& petal : petals) {
			updatePetal(petal, sec);
		}



		while (const std::optional event = window.pollEvent())
		{

			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}

			if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (mouse->button == sf::Mouse::Button::Left){

					std::cout << "X: " << mouse->position.x << '\n'
						<< "Y: " << mouse->position.y << std::endl;

				}
			}
		}

		scene.clear(sf::Color(15, 20, 45));

		for (const auto& star : stars) {
			scene.draw(star.CirclePulse);
			scene.draw(star.circleShape);
			
		}

		

        scene.draw(GanzBerg);

		scene.draw(ground);

		

		scene.draw(treeTrunk);
		scene.draw(branchLeft);
		scene.draw(branchRight);

		for (const auto& petal : petals) {
			scene.draw(petal.circleShape);
		}
		
		for (const auto& blossom : BlossomShapes)
		{
			scene.draw(blossom);	
		}
		
		scene.display();
		window.clear();
		window.draw(sceneSprite);
		window.display();
	}
	return 0;
}
