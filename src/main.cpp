// Magical Night: animated scene for my sister's wedding anniversary
#include<SFML/Graphics.hpp>//include SFML/Graphics
#include<iostream>
#include<cstddef> //size_t 
#include<vector>
#include<ctime> // std::time(nullptr)
#include<cstdlib> // std::rand(), std::srand()
#include<cmath>

sf::VertexArray GanzBerg(sf::PrimitiveType::Triangles, 27);
sf::VertexArray GanzBerg2(sf::PrimitiveType::Triangles, 19);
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
		float phase = std::rand() % 629 / 100.f; // random phase between 0 and 2π 

		if (i < 20) {
			positionX = 20.f + static_cast<float>(i) * 20.f;
			positionY = 20.f + static_cast<float>(i % 2) * 30.f;
		}
		else {
			positionX = 20.f + static_cast<float>(std::rand() % 460);
			positionY = 20.f + static_cast<float>(std::rand() % 120);
		}

		sf::CircleShape starShape = CreateCircle(radius, points, { positionX, positionY }, color);
		Star star = {
			starShape,
			radius,
			pulseSpeed,
			pulseAmount,
			CreateCircle(centerPulseRadius, 33,{ positionX + radius - centerPulseRadius, positionY + radius - centerPulseRadius }, sf::Color(255,255,255, 23)),
			centerPulseRadius,
			pulseAmountRadius,
			phase
		};
		stars.push_back(star);
	}
	return stars;
}
 
// create a function to load a texture from a file and return it
sf::Texture LoadTexture(const std::string& filename) {
	sf::Texture texture;
	texture.setSmooth(false);
	if (!texture.loadFromFile("assets/" + filename)) {
		std::cout << "Failed to load File: " << filename << std::endl;
	}
	return texture;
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
	sf::Sprite sceneSprite(scene.getTexture());

	sceneSprite.setScale({ 2.f, 2.f });
	scene.setSmooth(false);

	std::vector<Petal> petals;

	//Seed real time
	std::srand(static_cast<unsigned int>(std::time(NULL)));

	std::vector<Star> stars = CreateStars(100, 1.5f, 4, sf::Color::White, 2.0f, 0.5f, 2.5f, 1.0f);

	for (int i = 0; i < 3; i++) {
		float positionX = 85.f + static_cast<float>(i) * 40.f;
		Petal petal = {
			CreateCircle(2.f, 5,{ positionX, 160.f }, sf::Color::Magenta),
			sf::Vector2f(0.f, 10.f + static_cast<float>(std::rand() % 21)),
			sf::Vector2f(positionX, 160.f)
		};
		petals.push_back(petal);
	}

	for (int i = 0; i < 4; i++) {
		float positionX = 95.f + static_cast<float>(i) * 20.f;
		float positionY = 140.f;
		Petal petal = {
			CreateCircle(2.f, 5,{ positionX, positionY }, sf::Color::Magenta),
			sf::Vector2f(0.f, 10.f + static_cast<float>(std::rand() % 21)),
			sf::Vector2f(positionX, positionY)
		};
		petals.push_back(petal);
	}

	for (int i = 0; i < 4; i++) {
		if (i < 2) {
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
			float PositionTwoY = 140 + static_cast<float>(i - 2) * 20.f;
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
			GanzBerg[j].color = sf::Color(14, 29, 32);
		}
		else if (j % 3 == 1) {
			GanzBerg[j].position = { 40.f + xvertexoffset, 120.f };
			GanzBerg[j].color = sf::Color(20, 41, 43);
		}
		else {
			GanzBerg[j].position = { 90.f + xvertexoffset, 240.f };
			GanzBerg[j].color = sf::Color(16, 32, 35);
		}
	}

	for (std::size_t i = 0; i < GanzBerg2.getVertexCount(); i++) {
		float xvertexoffset = static_cast<float>(i / 3) * 90.f;
		if (i % 3 == 0) {
			GanzBerg2[i].position = { -50.f + xvertexoffset, 240.f };
			GanzBerg2[i].color = sf::Color(20, 28, 52);
		}
		else if (i % 3 == 1) {

			GanzBerg2[i].position = { 50.f + xvertexoffset, 80.f };
			GanzBerg2[i].color = sf::Color(27, 39, 69);
		}
		else {
			GanzBerg2[i].position = { 140.f + xvertexoffset, 240.f };
			GanzBerg2[i].color = sf::Color(22, 31, 56);
		}
	}

	sf::Texture Rock = LoadTexture("Rock.png");
	sf::Sprite RockSprite(Rock);
	RockSprite.setPosition({ 390.f, 188.f });
	RockSprite.setScale({ 0.2, 0.2 });
	sf::Sprite Rock2Sprite(Rock);
	Rock2Sprite.setPosition({ 340.f, 215.f });
	Rock2Sprite.setScale({ -0.2f, 0.2f });



	sf::Texture Moon = LoadTexture("Moon.png");
	int frameMoonWidth = Moon.getSize().x / 6;
	int frameMoonHeight = Moon.getSize().y;
	int frameIndex = 3;
	sf::Sprite MoonSprite(Moon);
	MoonSprite.setTextureRect(
		sf::IntRect({ frameIndex * frameMoonWidth, 0 },
			{ frameMoonWidth, frameMoonHeight })
	);
	MoonSprite.setOrigin({ frameMoonWidth / 2.f, frameMoonHeight / 2.f });
	MoonSprite.setPosition({ 440.f, 40.f });
	MoonSprite.setScale({ 0.5f,0.5f });

	sf::Texture MoonGlowing = LoadTexture("simple glowing.png");
	int frameGlowingWidht = MoonGlowing.getSize().x;
	int frameGlowingHeight = MoonGlowing.getSize().y;
	sf::Sprite MoonGlowingSprite(MoonGlowing);
	MoonGlowingSprite.setOrigin({ frameGlowingWidht / 2.f, frameGlowingHeight / 2.f });
	MoonGlowingSprite.setPosition({ 440.f, 40.f });
	MoonGlowingSprite.setScale({ 0.9f, 0.9f });

	sf::Texture CherryBlossom = LoadTexture("cherry-blossom.png");
	int frameCherryWidht = CherryBlossom.getSize().x / 32;
	int frameCherryHeight = CherryBlossom.getSize().y;
	sf::Sprite CherryBlossomSprite(CherryBlossom);
	CherryBlossomSprite.setTextureRect(sf::IntRect({ 0,0 }, { frameCherryWidht, frameGlowingHeight }));
	CherryBlossomSprite.setOrigin({ frameCherryWidht / 2.f, frameCherryHeight / 2.f });
	CherryBlossomSprite.setPosition({ 240.f, 135.f });
	CherryBlossomSprite.setScale({ 2.2f, 2.2f });

	//Create Ground
	sf::RectangleShape ground ({ 480.f, 60.f });
	ground.setPosition({ 0.f, 210.f });
	ground.setFillColor(sf::Color(20.f, 35.f, 45.f));							 

	//Create (treeTrunk)
	sf::RectangleShape treeTrunk({ 12.f, 65.f });
	treeTrunk.setPosition({ 120.f, 145.f });
	treeTrunk.setFillColor(sf::Color(75, 48, 55));

	//Create Vector of BlossomShapes and MoonShapes
	std::vector<sf::CircleShape> BlossomShapes{};

	//Create Blossom
	sf::CircleShape BlossomGeneral =  CreateCircle(35.5f, 100, {88.f , 100.f},sf::Color(225, 100, 155));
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

	sf::RectangleShape branchRight({ 6.f, 42.5f });
	branchRight.setOrigin({ 6.f, 85.f });
	branchRight.setPosition({ 126.f, 195.f });
	branchRight.setRotation(sf::degrees(-35.f));
	branchRight.setFillColor(sf::Color(95, 55, 65));

	
	

	float mountainOffset = 0.f;
	const float mountainSpeed = 10.f;
	const float mountainStep = 60.f;
	float mountainOffset2 = 0.f;
	const float mountainSpeed2 = 4.f;
	const float mountainStep2 = 90.f;

sf::Clock CherryClock;
	int frame = 0;
	const sf::Time frameTime = sf::milliseconds(120);

sf::Clock clock;
	while (window.isOpen()) {
		scene.clear(sf::Color(15, 20, 45));

		sf::Time time = clock.restart(); // use for frame time calculation To prevent the petal from shifting, we reset the time value.
		
		float sec = time.asSeconds(); 
		static float totalTime = 0.f;
		totalTime += sec; // we are gathering the elapsed time before the restart
		
		MoonSprite.rotate(sf::degrees(10.f * sec));

		for (const auto& star : stars) {
			scene.draw(star.CirclePulse);
			scene.draw(star.circleShape);
			
		}
		scene.draw(MoonGlowingSprite);
		scene.draw(MoonSprite);
		
		if (CherryClock.getElapsedTime() >= frameTime) {
			CherryClock.restart();
			frame = (frame + 1) % 32;
			CherryBlossomSprite.setTextureRect(sf::IntRect({ frame * frameCherryWidht ,0},{frameCherryWidht, frameGlowingHeight}));
		}

		// Update the mountain Offset
		mountainOffset += sec * mountainSpeed;
		// Reset the mountain offset when it reaches 60.f for a cyclic effect
		if (mountainOffset >= mountainStep) {
		mountainOffset = 0.f;
		}

		mountainOffset2 += sec * mountainSpeed2;

		if (mountainOffset2 >= mountainStep2){
			mountainOffset2 = 0.f;
		}
		
		sf::RenderStates states3;
		states3.transform.translate({ mountainOffset2, 0.f });
		scene.draw(GanzBerg2, states3);

		sf::RenderStates states4;
		states4.transform.translate({ mountainOffset2 - mountainStep2, 0.f });
		scene.draw(GanzBerg2, states4);

		// Draw the mountain with the offset to create a scrolling effect
		sf::RenderStates states;
		states.transform.translate({ mountainOffset, 0.f });
		scene.draw(GanzBerg, states);

		// Draw the mountain again with an offset -60.f to create seamless scrolling effect
		sf::RenderStates states2;
		states2.transform.translate({ mountainOffset - mountainStep, 0.f });
		scene.draw(GanzBerg, states2);

		
		for (auto& star : stars) {

			float pulse = std::sin(totalTime * star.pulseSpeed + star.phase);

			//float radius = star.BaseRadius + pulse * star.pulseAmount;
			//star.circleShape.setRadius(radius);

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

		scene.draw(ground);

		scene.draw(RockSprite);
		scene.draw(Rock2Sprite);

		scene.draw(CherryBlossomSprite);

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
