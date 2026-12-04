'use strict';
const FIELDS = ['firstname', 'lastname', 'age', 'isMale'];
const EDITABLE_TEXT_FIELDS = ['firstname', 'lastname', 'age'];
const API_URL = './api/people';
const $ = (selector) => document.querySelector(selector);

// Convert a boolean or string gender representation into a symbol
const toGenderSymbol = (isMale) => [true, 'true', '♂'].includes(isMale) ? '♂' : '♀';

// Validate person payload before sending it to the API
const isValidPerson = ({ firstname, lastname, age }) => Boolean(firstname) && Boolean(lastname) && Number.isInteger(age) && age >= 0;

// Perform a JSON HTTP request and throw on non-OK responses
const requestJson = async (url, options = {}) => {
	const res = await fetch(url, options);
	if (!res.ok) throw new Error(`HTTP ${res.status}`);
	return res.json();
};

// CREATE: add a new person record
const addPerson = async () => {
	const person = {
		firstname: $('#firstname_X')?.value.trim() ?? '',
		lastname: $('#lastname_X')?.value.trim() ?? '',
		age: Number.parseInt($('#age_X')?.value.trim() ?? '', 10),
		isMale: $('#isMale_X')?.value === 'true'
	};

	if (!isValidPerson(person)) {
		alert('Something is wrong!');
		return;
	}

	try {
		await requestJson(API_URL, {
			method: 'POST',
			headers: { 'Content-Type': 'application/json' },
			body: JSON.stringify(person)
		});
		await people();
	} catch (err) {
		console.error('Failed to create person:', err);
		alert('Unable to add person.');
	}
};

// READ: fetch the full list of people from the server
const personList = async () => {
	try {
		const data = await requestJson(API_URL);
		return Array.isArray(data) ? data : [];
	} catch (err) {
		console.error('Failed to load people:', err);
		return [];
	}
};

// UPDATE: update an existing person record by index
const modifyPerson = async (id = -1, person = {}) => {
	try {
		const updated = await requestJson(`${API_URL}/${id}`, {
			method: 'PUT',
			headers: { 'Content-Type': 'application/json' },
			body: JSON.stringify(person)
		});
		console.log('Updated person:', updated);
		await people();
	} catch (err) {
		console.error('Failed to update person:', err);
		alert('Unable to update record.');
	}
};
// DELETE: remove a person record by index
const removePerson = async (id = -1) => {
	try {
		const deleted = await requestJson(`${API_URL}/${id}`, { method: 'DELETE' });
		console.log('Deleted person:', deleted);
		await people();
	} catch (err) {
		console.error('Failed to delete person:', err);
		alert('Unable to delete record.');
	}
};
// UI: reset quick-add form inputs
const erase = () => {
	FIELDS.forEach((field) => {
		const input = $(`#${field}_X`);
		if (input) input.value = '';
	});
};
// UI: switch a table row into inline edit mode
const editPerson = (id) => {
	EDITABLE_TEXT_FIELDS.forEach((field) => {
		const cell = $(`#${field}_${id}`);
		const currentValue = cell?.textContent.trim() ?? '';
		const inputType = field === 'age' ? 'number' : 'text';
		if (cell) {
			cell.innerHTML = `
				<input
					id="edit_${field}_${id}"
					type="${inputType}"
					value="${currentValue}"
				/>
			`;
		}
	});
	const genderCell = $(`#isMale_${id}`);
	const isMale = genderCell?.dataset.value === 'true';
	if (genderCell) {
		genderCell.innerHTML = `
			<select id="edit_isMale_${id}" aria-label="edit isMale">
				<option value="true" ${isMale ? 'selected' : ''}>♂</option>
				<option value="false" ${!isMale ? 'selected' : ''}>♀</option>
			</select>
		`;
	}
	const toggleBtn = $(`#toggle_${id}`);
	const abortBtn = $(`#abort_${id}`);

	if (toggleBtn) {
		toggleBtn.className = 'toggle_off';
		toggleBtn.onclick = async () => {
			const updatedPerson = {
				firstname: $(`#edit_firstname_${id}`)?.value.trim() ?? '',
				lastname: $(`#edit_lastname_${id}`)?.value.trim() ?? '',
				age: Number.parseInt($(`#edit_age_${id}`)?.value ?? '', 10),
				isMale: $(`#edit_isMale_${id}`)?.value === 'true'
			};
			if (!isValidPerson(updatedPerson)) {
				alert('Please check the entered fields before saving.');
				return;
			}
			await modifyPerson(id, updatedPerson);
		};
	}
	if (abortBtn) {
		abortBtn.className = 'abort';
		abortBtn.onclick = () => people();
	}
};
// UI: re-render the people table and clear the input form
const people = async () => {
	$('#peopleLst').innerHTML = (await personList())
		.map((p, id) => `
			<tr>
				<td id="firstname_${id}">${p.firstname}</td>
				<td id="lastname_${id}">${p.lastname}</td>
				<td id="age_${id}">${p.age}</td>
				<td id="isMale_${id}" data-value="${Boolean(p.isMale)}">${toGenderSymbol(p.isMale)}</td>
				<td id="toggle_${id}" class="toggle_on" onclick="editPerson(${id})"></td>
				<td id="abort_${id}" class="delete" onclick="removePerson(${id})"></td>
			</tr>
		`).join('');
	erase();
};
