from uvicorn import run
from fastapi import FastAPI, Request
from fastapi.responses import HTMLResponse
from fastapi.staticfiles import StaticFiles
from fastapi.templating import Jinja2Templates
from model import Person
from typing import Annotated
from pydantic import AfterValidator

app = FastAPI(
	title = 'People Management CLI'
)

templates = Jinja2Templates (
	directory = 'templates'
)

app.mount(
	'/static',
	app = StaticFiles(directory = 'static'),
	name = 'static'
)

peopleLst:list[Person] = []

def check_index(v: int) -> int:
	assert v >= 0 and v < len(peopleLst), 'Invalid index'
	return v

ValidId = Annotated[int, AfterValidator(check_index)]

@app.post('/api/people', tags=['people'])
async def add_person(p:Person):
	peopleLst.append(p)
	return p

@app.get('/api/people', tags=['people'])
async def show_people():
	return peopleLst

@app.delete('/api/people/{id}', tags=['people'])
async def delete_person(id:ValidId):
	return peopleLst.pop(id)

@app.put('/api/people/{id}', tags=['people'])
async def modify_person(p:Person, id:ValidId):
	peopleLst[id] = p
	return p

@app.get('/', response_class = HTMLResponse)
async def home(req:Request):
	return templates.TemplateResponse( req, 'people.html', { } )

if __name__ == '__main__':
	run(
		'main:app',
		http = 'httptools',
		host = '0.0.0.0',
		port = 3000,
		reload = True
	)
