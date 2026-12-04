from pydantic import BaseModel, Field

class Person(BaseModel):
	firstname:str	=	Field(description= 'firstname', default= 'firstname', min_length= 2, max_length= 50)
	lastname:str	=	Field(description= 'lastname', default= 'lastname', min_length= 2, max_length= 50)
	age:int			=	Field(description= 'age', default= 17, ge= 0, le= 100)
	isMale:bool		=	Field(description= 'gender', default= True)
