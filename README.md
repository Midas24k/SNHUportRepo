# SNHUportRepo


This repository serves as a collection of projects, assignments, and other work completed throughout my Computer Science program at Southern New Hampshire University.

The purpose of this repository is to document my progress as a developer and demonstrate the skills I have developed across different areas of computer science. Each course folder contains selected projects or portfolio artifacts that represent the concepts, tools, and techniques covered in that class.

## Repository Purpose

This portfolio is used to:

* Organize completed coursework by course
* Preserve major projects and portfolio submissions
* Demonstrate growth in programming and software development
* Showcase experience with system analysis, software design, databases, algorithms, and application development
* Provide examples of technical documentation, diagrams, source code, and project planning
* Maintain a long-term record of work that can be referenced by instructors, employers, and future projects

## Repository Structure

Projects are organized into folders based on the course in which they were completed.

```text
Computer-Science-Portfolio/
│
├── CS-XXX-Course-Name/
│   ├── Project-One/
│   ├── Project-Two/
│   └── README.md
│
├── CS-XXX-Course-Name/
│   └── ...
│
└── README.md
```

Individual course folders may contain source code, project documentation, UML diagrams, reports, presentations, technical requirements, or other supporting materials depending on the course.

## Skills Demonstrated

The projects within this repository may include work involving:

* Software development
* Object-oriented programming
* System analysis and design
* UML modeling
* Data structures and algorithms
* Database design
* Web development
* Software security
* Testing and debugging
* Technical documentation
* Requirements analysis
* Version control with Git and GitHub

## About This Portfolio

This repository will continue to grow as I complete additional coursework and projects. The goal is to maintain a portfolio that shows not only completed work, but also the progression of my problem-solving, development, and system design skills over time.

## CS 230 Operating Platforms 2026

The Gaming Room Software Design Document

Briefly summarize The Gaming Room client and their software requirements.

The Gaming Room was a client looking to expand its existing Android game, Draw It or Lose It, into a web-based application that could be accessed across multiple platforms. The game allows teams to compete by guessing images as they are gradually revealed. The client needed a solution that would support multiple teams and players while maintaining unique game and team names. The application also needed to be scalable, secure, and capable of supporting multiple users simultaneously.

What did you do particularly well in developing this documentation?

I believe one of my strengths was breaking down the client's requirements and translating them into practical technical recommendations. I focused on comparing different operating platforms and identifying which options would best support the game's performance, security, and scalability. I also worked to make the documentation understandable so that both the client and development team could follow the reasoning behind my recommendations.

What about the process of working through a design document did you find helpful when developing the code?

Working through the design document helped me understand the importance of planning before jumping into development. Identifying requirements, constraints, and system architecture early made it easier to understand how different components should work together. It also helped me see how design decisions, such as using a singleton pattern to manage the game service, could prevent issues and improve the overall structure of the application.

If you could choose one part of your work on these documents to revise, what would you pick? How would you improve it?

If I could revise one area, I would expand the discussion around scalability and performance testing. Although I identified approaches for supporting multiple users, I would like to include more specific examples of how the application would perform as the number of players increases. I would also incorporate testing scenarios and performance benchmarks to better support my recommendations.

How did you interpret the user's needs and implement them into your software design? Why is it important to consider the user's needs when designing?

I started by identifying what The Gaming Room wanted to accomplish and then considered the technical requirements needed to support those goals. Since the client wanted the game to work across multiple platforms, I focused on a web-based approach that would provide accessibility without requiring separate applications for every operating system. I also considered security, user authentication, and the ability to manage multiple game sessions.

Understanding user needs is important because a technically sound application can still fail if it does not solve the client's actual problem. Keeping those needs at the center of the design helps ensure the final product is functional, reliable, and useful.

How did you approach designing software? What techniques or strategies would you use in the future to analyze and design a similar software application?

My approach was to understand the requirements first, identify potential constraints, and then evaluate different solutions before making a recommendation. I used object-oriented programming principles, design patterns, and comparisons of operating system architectures to guide my decisions.

In future projects, I would continue using this structured approach while placing more emphasis on early testing, scalability, and security. I would also make use of diagrams, prototypes, and regular feedback to identify potential issues before development gets too far along. This project reinforced that good software development involves more than writing code. It requires planning, communication, and understanding how individual technical decisions affect the entire application.

## CS 300 Data Structures and Algorithms

Course Overview

Throughout CS 300, I developed a better understanding of how data structures and algorithms influence software performance, organization, and functionality. The projects challenged me to think beyond simply writing code that works and consider how efficiently a program handles information and how easily it can be maintained.

What was the problem you were solving in the projects for this course?

The main problem I worked on was developing a course advising application for the Computer Science department at ABCU. Academic advisors needed a way to load course information, display a complete list of courses in alphanumeric order, and look up individual courses along with their prerequisites.

In Project One, I evaluated different data structures to determine which approach would best support these requirements. In Project Two, I applied that planning to develop a C++ application that could organize and retrieve course information.

How did you approach the problem? Consider why data structures are important to understand.

I approached the problem by breaking down the application requirements and identifying the operations the program needed to perform. I compared vectors, hash tables, and binary search trees, focusing on their run-time performance, memory usage, and ability to organize and retrieve information.

This helped me understand that selecting a data structure is not just about storing information. The choice affects how efficiently an application searches, sorts, and processes data. I also learned that the best solution depends on the specific requirements rather than simply choosing the structure with the fastest individual operation.

How did you overcome any roadblocks you encountered while going through the activities or project?

One of the challenges I encountered was translating pseudocode into working C++ code while keeping the program organized. Reading data from files, validating input, and correctly handling course prerequisites required additional attention.

I worked through these challenges by breaking larger problems into smaller functions, reviewing the program logic, and testing individual operations. I also used feedback from earlier assignments to improve how clearly I documented algorithms and explained my design decisions. This reinforced the importance of testing and making adjustments throughout development rather than waiting until the entire program is complete.

How has your work on this project expanded your approach to designing software and developing programs?

These projects changed how I approach software development by encouraging me to focus more on planning before implementation. Previously, I was more focused on getting a program to produce the expected results. Now, I pay closer attention to how information flows through the application, how different components interact, and how design decisions affect performance.

I also gained a better appreciation for analyzing run-time complexity and memory requirements before selecting an approach. Understanding these trade-offs helps me make more informed decisions when developing applications.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

My experience in CS 300 reinforced the importance of writing code that other developers can understand and modify. I became more intentional about using descriptive variable names, separating functionality into manageable functions, and keeping the overall program structure organized.

I also learned the value of input validation, consistent formatting, and documenting important logic. These practices make it easier to identify problems, update functionality, and expand an application without having to rewrite large portions of the code.

Moving forward, I plan to apply these principles to future projects by balancing functionality, efficiency, and maintainability. CS 300 helped me recognize that successful software development is not just about solving the immediate problem, but also about creating a solution that can continue to grow and improve.

# CS 330: Computational Graphics and Visualization

## Project Overview

This project demonstrates my ability to design and develop an interactive 3D environment using C++, OpenGL, and Visual Studio. Throughout the course, I applied geometric modeling, texture mapping, lighting, camera navigation, and projection techniques to create a functional 3D scene.

## How do I approach designing software?

My approach to designing software begins with understanding the requirements and breaking the project into smaller, manageable components. Working on my 3D scene helped me develop new skills in spatial reasoning, geometric modeling, object placement, texture mapping, and lighting. I learned how individual design decisions influence the appearance, functionality, and overall user experience of an application.

Throughout the project, I followed an incremental design process that involved analyzing a reference image, identifying the necessary objects, constructing their shapes, and gradually introducing textures, lighting, and interactive controls. This approach allowed me to focus on individual requirements without becoming overwhelmed by the entire project. I can apply these same strategies to future software development projects by prioritizing modular design, maintainability, and continuous evaluation.

## How do I approach developing programs?

My approach to developing programs involves breaking complex requirements into smaller tasks, implementing solutions, testing functionality, and making improvements based on the results. During this project, I gained experience working with OpenGL, transformation matrices, shaders, camera controls, and different projection methods. I also incorporated meaningful console logging and navigation instructions to improve usability.

Iteration played a significant role throughout the development process. Each milestone introduced new requirements that built upon the previous implementation. I regularly tested my code, resolved errors, and adjusted the scene to improve its functionality and visual presentation. As the project progressed, I became more intentional about organizing my code, using meaningful naming conventions, separating responsibilities, and validating functionality before introducing additional features.

## How can computer science help me in reaching my goals?

Computational graphics and visualization have expanded my understanding of how mathematical concepts and programming work together to create interactive applications. My experience with coordinate systems, transformation matrices, lighting, and rendering will provide a valuable foundation for future computer science courses involving mathematics, algorithms, simulation, and software development.

Professionally, my goal is to continue developing my skills as a full-stack software developer while leveraging my experience in operations management. The visualization techniques I learned throughout this course can be applied to interactive dashboards, warehouse simulations, operational planning tools, and applications that communicate complex information visually. These skills will help me develop software solutions that are both functional and engaging while improving how users interact with information.

## Technologies Used

- C++
- OpenGL
- GLSL
- GLFW
- GLEW
- GLM
- Microsoft Visual Studio

## Project Features

- Three-dimensional geometric modeling
- Texture mapping and material properties
- Ambient, diffuse, and specular lighting
- Interactive keyboard and mouse navigation
- Adjustable camera movement speed
- Perspective and orthographic projection
- Console navigation instructions and event logging

## Portfolio Artifacts

- 3D Scene Project ZIP
- Design Decisions Document

## Author

Roderick L. Hughey  
Southern New Hampshire University  
Bachelor of Science in Computer Science

## CS 305: Software Security

Roderick L. Hughey
Southern New Hampshire University

Project Overview

Artemis Financial is a financial consulting company that develops individualized financial plans for its clients. The company needed assistance identifying security vulnerabilities within its existing software application and implementing security measures to protect sensitive financial information. My responsibility as a software developer for Global Rain was to assess the application, identify potential security risks, and implement appropriate mitigation techniques.

Vulnerability Assessment and Secure Coding

One area where I performed well was identifying vulnerable dependencies through static analysis and reviewing the application for potential security weaknesses. I used OWASP Dependency-Check to identify known vulnerabilities and evaluate their potential impact. Coding securely is important because it protects sensitive information, reduces the risk of cyberattacks, and helps organizations maintain customer trust. Software security also contributes to business continuity and reduces the financial and reputational risks associated with data breaches.

Challenges and Learning Experience

One of the most challenging aspects of the vulnerability assessment was distinguishing legitimate security concerns from potential false positives. Learning how to interpret vulnerability reports, research Common Vulnerabilities and Exposures (CVEs), and determine appropriate mitigation strategies helped me understand that automated security tools still require critical thinking and manual evaluation.

Increasing Layers of Security

I increased the application's layers of security by implementing SHA-256 checksum verification, configuring HTTPS, and working with digital certificates to support encrypted communications. These measures helped address data integrity and confidentiality. In future projects, I would use OWASP Dependency-Check, the OWASP Top 10, the National Vulnerability Database, manual code reviews, and additional security testing tools to assess vulnerabilities and select appropriate mitigation techniques based on risk and severity.

Functional and Security Testing

I evaluated the application's functionality by running the software and testing its security-related features through a web browser. After refactoring the application, I performed additional dependency analysis to evaluate whether the changes introduced new known vulnerabilities. This process reinforced the importance of conducting security testing throughout the software development life cycle rather than treating security as a final development step.

Resources, Tools, and Coding Practices

Throughout this course, I gained experience using Java, Spring Boot, Maven, OWASP Dependency-Check, Java Keytool, SHA-256 hashing, and HTTPS configuration. I also developed a better understanding of dependency management, vulnerability assessment, certificate generation, and secure coding practices. These skills will be valuable in future academic assignments and professional software development projects, particularly when developing applications that handle sensitive customer information.

Professional Portfolio

I would present my completed Artemis Financial Practices for Secure Software Report to potential employers as an example of my ability to identify security vulnerabilities, implement mitigation strategies, and evaluate application security. This project demonstrates my understanding of secure software development and my ability to integrate security practices into the development process. As a full-stack developer, I intend to apply these principles when building web applications, mobile applications, and business automation solutions.

Skills Demonstrated

Secure software development

Vulnerability assessment and mitigation

Static application security analysis

OWASP Dependency-Check

Java and Spring Boot

SHA-256 cryptographic hashing

HTTPS and TLS configuration

Digital certificate generation

Secure dependency management

Software security testing

Portfolio Artifact

Artemis Financial Practices for Secure Software Report (Project Two

# CS 320: Software Test Automation and Quality Assurance

## Project Overview

This repository showcases my work in software testing, automation, and quality assurance. Throughout CS 320, I developed Java-based services and implemented automated unit tests using JUnit to verify functionality, validate software requirements, and identify potential defects. The included artifacts demonstrate my understanding of software development and the importance of incorporating testing throughout the development lifecycle.

## How can I ensure that my code, program, or software is functional and secure?

I can ensure that my software is functional and secure by incorporating testing throughout the development process rather than waiting until development is complete. During this course, I used JUnit to verify functionality, validate input, test boundary conditions, and evaluate how my software responded to invalid data. For example, when developing the contact service, I focused on validating contact IDs, character limits, phone numbers, and required fields. Moving forward, I plan to incorporate automated regression testing, dependency scanning, secure coding practices, and continuous integration into my development workflow. These practices can help identify defects and vulnerabilities before software reaches production.

## How do I interpret user needs and incorporate them into a program?

I interpret user needs by breaking down requirements into specific, measurable, and testable objectives. During Project One, I translated customer requirements into validation rules, service methods, and corresponding unit tests. This approach helped me maintain alignment between the expected functionality and the actual behavior of the software. I also recognize that communication and feedback are essential because requirements can evolve throughout development. My goal is to develop software that not only meets technical specifications but also solves the intended problem and provides value to the user.

## How do I approach designing software?

My approach to software design begins with understanding the problem, identifying requirements, and breaking the application into manageable components. I prioritize modularity, maintainability, efficiency, and scalability while keeping testing in mind throughout development. This course reinforced the importance of designing software that is easy to test and maintain. As a full-stack developer, I intend to apply these principles to future web applications, mobile applications, and business automation solutions. Incorporating automated testing into my development workflow will help me build more reliable software while reducing the likelihood of introducing defects when implementing new features.

## Technologies and Skills Demonstrated

- Java
- JUnit 5
- Automated unit testing
- Software quality assurance
- Boundary value analysis
- Input validation
- Exception handling
- Requirements-based testing
- Object-oriented programming
- Software development lifecycle

## Author

Roderick L. Hughey

Bachelor of Science in Computer Science

Southern New Hampshire University
