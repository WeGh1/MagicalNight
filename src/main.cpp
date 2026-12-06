// Magical Night: animated scene for my sister's wedding anniversary
#include<SFML/Graphics.hpp>//include SFML/Graphics
#include<iostream>
#include<cstddef>
#include<vector>

sf::VertexArray Mountain(sf::PrimitiveType::Triangles, 9); 
sf::VertexArray GanzBerg(sf::PrimitiveType::Triangles, 27);
sf::VertexArray MountainRange(sf::PrimitiveType::TriangleStrip, 24);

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

int main() {
	sf::RenderWindow window
	(
		sf::VideoMode
		({ 960, 540 }),
		"Magical Night"
	);

	sf::RenderTexture 
		scene({ 480, 270 });

	// way to Display the rendered texture inside our game window
	sf::Sprite 
		sceneSprite(
			scene.getTexture()
		);

	sceneSprite.setScale({ 2.f, 2.f });
	scene.setSmooth(false);

	std::vector<Petal> petals;
	
	for (int i = 0; i < 3; i++) {
		float positionX = 85.f + static_cast<float> (i) * 40.f;
		Petal petal = { 
			CreateCircle(2.f, 5,{ positionX, 160.f }, sf::Color::Magenta),
			sf::Vector2f(0.f,10.f),
			sf::Vector2f(positionX, 160.f)
		};
			petals.push_back(petal);
		}
	for (int i = 0; i < 4; i++) {
		float positionX = 95.f + static_cast<float>(i) * 20.f;
		float positionY = 140.f;
		Petal petal = {
			CreateCircle(2.f, 5,{ positionX, positionY }, sf::Color::Magenta),
			sf::Vector2f(0.f, 10.f),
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
	sf::RectangleShape 
		ground
		({ 480.f, 60.f });

	ground.setPosition({ 0.f, 210.f });
	ground.setFillColor(sf::Color(20.f, 35.f, 45.f));

	sf::ConvexShape hill;
	hill.setPointCount(7);
	hill.setPoint(0, { 0.f, 120.f });
	hill.setPoint(1, { 0.f, 85.f });

	hill.setPoint(2, { 60.f, 45.f });

	hill.setPoint(3, { 130.f, 15.f });

	hill.setPoint(4, { 200.f, 55.f });
	hill.setPoint(5, { 240.f, 85.f });
	hill.setPoint(6, { 240.f, 120.f });

	hill.setFillColor(sf::Color(25, 55, 45));
	hill.setPosition({ 240.f, 115.f });

	//sf::Vertex Mountain(sf::PrimitiveType::Triangles, 6);
	sf::Vertex vertex;
	vertex.position = { 250.f, 210.f };
	vertex.color = sf::Color::Green;
	Mountain[0] = vertex;

	//Mountain[0].position = { 250.f, 210.f };
	Mountain[1].position = { 300.f, 140.f };
	Mountain[2].position = { 350.f, 210.f };

	Mountain[3].position = { 330.f, 210.f };
	Mountain[4].position = { 380.f, 160.f };
	Mountain[5].position = { 430.f, 210.f };

	Mountain[6].position = { 400.f, 210.f };
	Mountain[7].position = { 470.f, 115.f };
	Mountain[8].position = { 480.f, 210.f };

	Mountain[0].color = sf::Color(25, 55, 45);
	Mountain[1].color = sf::Color(65, 85, 75);
	Mountain[2].color = sf::Color(25, 55, 45);

	Mountain[3].color = sf::Color(25, 55, 45);
	Mountain[4].color = sf::Color(65, 75, 75);
	Mountain[5].color = sf::Color(25, 55, 45);

	Mountain[6].color = sf::Color(25, 55, 45);
	Mountain[7].color = sf::Color(85, 125, 85);
	Mountain[8].color = sf::Color(25, 55, 45);
								 
	//Create ForwardHill
	sf::CircleShape Forwardhill(90.f, 100.f);
	Forwardhill.setPosition({ 240.f, 115.f });
	Forwardhill.setScale({ 2.7f, 1.6f });
	Forwardhill.setFillColor(sf::Color(35, 65, 65));

	//TriangleStrip, 8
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

	sf::ConvexShape backhill;
	backhill.setPointCount(7);
	backhill.setFillColor(sf::Color(15, 75, 40));
	backhill.setPoint(0, {0.f, 120.f});
	backhill.setPoint(1, {30.f, 90.f});
	backhill.setPoint(2, {60.f, 75.f});
	backhill.setPoint(3, {120.f, 55.f});
	backhill.setPoint(4, {180.f, 75.f});
	backhill.setPoint(5, {195.f, 90.f});
	backhill.setPoint(6, { 220.f, 120.f });
	backhill.setPosition({ 20.f, 90.f });
	//Create BackHill
	sf::CircleShape BackHill(100.f, 100);
	BackHill.setPosition({ -100.f, 150.f });
	BackHill.setScale({ 2.f, 0.7f });
	BackHill.setFillColor(sf::Color(35, 65, 80));

	//Create STVOL (treeTrunk)
	sf::RectangleShape treeTrunk({ 12.f, 65.f });
	treeTrunk.setPosition({ 120.f, 145.f });
	treeTrunk.setFillColor(sf::Color(75, 48, 55));
	
	//sf::CircleShape BlossomGeneral(35.5f, 100);
	//BlossomGeneral.setPosition({ 88.f,100.f });
	//BlossomGeneral.setFillColor(sf::Color(225, 100, 155));
	//Create Blossom
	sf::CircleShape BlossomGeneral = CreateCircle(35.5f, 100, {88.f , 100.f}, sf::Color(225, 100, 155));
	BlossomShapes.push_back(BlossomGeneral);
	//sf::CircleShape BlossomOne(22.5f, 100);
	//BlossomOne.setFillColor(sf::Color(190, 75, 125));
	//BlossomOne.setPosition({ 82.5f, 90.f });

	sf::CircleShape BlossomOne = CreateCircle(22.5f, 100, { 82.5f, 90.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomOne);
	//sf::CircleShape BlossomTwo(22.5f, 100);
	//BlossomTwo.setFillColor(sf::Color(190, 75, 125));
	//BlossomTwo.setPosition({ 125.f, 90.f });

	sf::CircleShape BlossomTwo = CreateCircle(22.5f, 100, { 125.f, 90.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomTwo);
	//sf::CircleShape BlossomTree(22.5f, 100);
	//BlossomTree.setFillColor(sf::Color(190, 75, 125));
	//BlossomTree.setPosition({ 80.f, 135.f });

	sf::CircleShape BlossomTree = CreateCircle(22.5f, 100, { 80.f, 135.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomTree);
	//sf::CircleShape BlossomFear(22.5f, 100);
	//BlossomFear.setFillColor(sf::Color(190, 75, 125));
	//BlossomFear.setPosition({ 125.f, 135.f });

	sf::CircleShape BlossomFear = CreateCircle(22.5f, 100, { 125.f, 135.f }, sf::Color(190, 75, 125));
	BlossomShapes.push_back(BlossomFear);
	//sf::CircleShape SmallBlossomOne(12.5f, 100);
	//SmallBlossomOne.setFillColor(sf::Color(250, 175, 205));
	//SmallBlossomOne.setPosition({ 75.f, 120.f });

	sf::CircleShape SmallBlossomOne = CreateCircle(12.5f, 100, { 75.f,120.f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(SmallBlossomOne);
	//sf::CircleShape SmallBlossomTwo(12.5f, 100);
	//SmallBlossomTwo.setFillColor(sf::Color(250, 175, 205));
	//SmallBlossomTwo.setPosition({ 150.f, 122.5f });

	sf::CircleShape SmallBlossomTwo = CreateCircle(12.5f, 100, { 150.f,122.5f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(SmallBlossomTwo);
	//sf::CircleShape SmallBlossomTree(12.5f, 100);
	//SmallBlossomTree.setFillColor(sf::Color(250, 175, 205));
	//SmallBlossomTree.setPosition({ 114.f, 87.5f });

	sf::CircleShape SmallBlossomTree = CreateCircle(12.5f, 100, { 114.f, 87.5f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(SmallBlossomTree);
	//sf::CircleShape BlossomLightOne(9.f, 100);
	//BlossomLightOne.setPosition({ 92.5f, 97.5f });
	//BlossomLightOne.setFillColor(sf::Color(250, 175, 205));

	sf::CircleShape BlossomLightOne = CreateCircle(9.f, 100,{92.5f, 97.5f }, sf::Color(250, 175, 205));
	BlossomShapes.push_back(BlossomLightOne);
	//sf::CircleShape BlossomLightTwo(9.f, 100);
	//BlossomLightTwo.setPosition({ 140.f, 122.5f });
	//BlossomLightTwo.setFillColor(sf::Color(255, 215, 230));

	sf::CircleShape	BlossomLightTwo = CreateCircle(9.f, 100, { 140.f, 122.5f }, sf::Color(255, 215, 230));
	BlossomShapes.push_back(BlossomLightTwo);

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

		sf::Time time = clock.restart();
		float sec = time.asSeconds();
		for (auto& petal : petals) {
			float positionX = petal.circleShape.getPosition().x;
			float positionY = petal.circleShape.getPosition().y;
			if (positionY > 208.f) {
				petal.circleShape.setPosition(petal.StartPosition);
			}
		}

		while (const std::optional event = window.pollEvent())
		{

			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}

			if (const auto* mouse =
				event->getIf<sf::Event::MouseButtonPressed>())
			{
				if (mouse->button == sf::Mouse::Button::Left)
				{
					std::cout << "X: " << mouse->position.x
						<< " Y: " << mouse->position.y << std::endl;
					//branchRight.setPosition({
					//	static_cast<float>(mouse->position.x),
					//	static_cast<float>(mouse->position.y)
						//});
				}
			}
		}
		
		for (auto& petal : petals) {
			petal.circleShape.move(petal.speed * sec);
		}
		scene.clear(sf::Color(15, 20, 45));

		scene.draw(GanzBerg);
		

		//scene.draw(backhill);
		//scene.draw(Mountain);
		//scene.draw(MountainRange);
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
