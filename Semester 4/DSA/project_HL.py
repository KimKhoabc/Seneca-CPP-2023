import os
import time
from datetime import datetime

# Define relative paths based on the current script location
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
PARIS_DIR = os.path.join(BASE_DIR, "paris")

# File paths
nocs_path = os.path.join(PARIS_DIR, "nocs.csv")
country_path = os.path.join(BASE_DIR, "olympics_country.csv")
new_country_path = os.path.join(BASE_DIR, "new_olympics_country.csv")
athlete_path = os.path.join(PARIS_DIR, "athletes.csv")
existing_athletes_path = os.path.join(BASE_DIR, "olympic_athlete_bio.csv")
output_athletes_path = os.path.join(BASE_DIR, "new_olympic_athlete_bio.csv")
athlete_event_results_path = os.path.join(BASE_DIR, "olympic_athlete_event_results.csv")
paris_athlete_event_results_path = os.path.join(PARIS_DIR, "medallists.csv")
new_athlete_event_results_path = os.path.join(BASE_DIR, "new_olympic_athlete_event_results.csv")
games_path = os.path.join(BASE_DIR, "olympics_games.csv")
paris_games_path = os.path.join(PARIS_DIR, "events.csv")
new_games_path = os.path.join(BASE_DIR, "new_olympics_games.csv")
medal_tally_path = os.path.join(BASE_DIR, "new_medal_tally.csv")

# Read CSV function
def read_csv(file_path):
    data = []
    try:
        with open(file_path, 'r', encoding='utf-8-sig') as file:
            headers = file.readline().strip().split(',')
            for line in file:
                values = []
                current_value = ""
                in_quote = False
                for char in line:
                    if char == '"':
                        in_quote = not in_quote
                    elif char == ',' and not in_quote:
                        values.append(current_value.strip())
                        current_value = ""
                    else:
                        current_value += char
                values.append(current_value.strip())
                row = dict(zip(headers, values))
                data.append(row)
    except FileNotFoundError:
        print(f"Error: File {file_path} not found.")
    return data

# Write CSV function
def write_csv(file_path, data, headers):
    try:
        with open(file_path, 'w', encoding='utf-8', newline='') as file:
            file.write(','.join(headers) + '\n')
            for row in data:
                line = []
                for header in headers:
                    value = row.get(header, '')
                    if isinstance(value, dict):
                        value = str(value)
                    elif not isinstance(value, str):
                        value = str(value)
                    if ',' in value or '"' in value:
                        value = '"' + value.replace('"', '""') + '"'
                    line.append(value)
                file.write(','.join(line) + '\n')
    except Exception as e:
        print(f"Error writing to file {file_path}: {e}")

# Remove duplicates function
def remove_duplicates(raw_data, existing_data, key_fields):
    existing_keys = set()
    for item in existing_data:
        key = tuple(item.get(field, '') for field in key_fields)
        existing_keys.add(key)
    new_records = []
    for record in raw_data:
        key = tuple(record.get(field, '') for field in key_fields)
        if key not in existing_keys:
            new_records.append(record)
            existing_keys.add(key)
    return new_records

# Assign athlete IDs
def assign_athlete_ids(new_records, existing_athletes):
    max_id = max(
        int(athlete['athlete_id']) for athlete in existing_athletes if athlete.get('athlete_id', '').isdigit()
    ) if existing_athletes else 0
    for i, record in enumerate(new_records):
        record['athlete_id'] = str(max_id + i + 1)
    return new_records

# Assign unique IDs for general use
def assign_unique_ids(new_records, existing_records, id_field):
    max_id = max(
        int(record[id_field]) for record in existing_records if record.get(id_field, '').isdigit()
    ) if existing_records else 0
    for i, record in enumerate(new_records):
        record[id_field] = str(max_id + i + 1)
    return new_records

# Convert date to standard format
def convert_date(date_str):
    if not date_str or date_str.strip() == "":
        return ""
    date_str = date_str.strip()
    formats = [
        '%d-%b-%Y', '%d-%b-%y', '%Y-%m-%d', '%d %B %Y',
        '%B %d, %Y', '%Y', '%d/%m/%Y', '%d/%m/%y',
        '%d-%m-%Y', '%d-%m-%y', '%B %Y', '%b %Y'
    ]
    for fmt in formats:
        try:
            dt = datetime.strptime(date_str, fmt)
            if '%y' in fmt and dt.year > datetime.now().year:
                dt = dt.replace(year=dt.year - 100)
            if dt.year > datetime.now().year or dt.year < 1850:
                return ''
            return f"{dt.day:02d}-{dt.strftime('%b')}-{dt.year}"
        except ValueError:
            continue
    return ''

# Calculate age
def calculate_age(birth_date_str, edition):
    if not birth_date_str or not edition:
        return ''
    try:
        # Extract the year from the edition
        year_part = None
        for part in edition.replace('-', ' ').replace(',', ' ').split():
            if part.isdigit() and len(part) == 4:
                year_part = int(part)
                break
        if year_part is None:
            return ''
        olympics_year = year_part
        birth_date = datetime.strptime(birth_date_str, '%d-%b-%Y')
        age = olympics_year - birth_date.year
        # Adjust age if the athlete hasn't had their birthday yet by the time of the Olympics
        olympics_date = datetime(olympics_year, 7, 15)  # Assuming Olympics mid-July
        if (birth_date.month, birth_date.day) > (olympics_date.month, olympics_date.day):
            age -= 1
        if age <= 0:
            return ''
        return age
    except (ValueError, IndexError):
        return ''

# Clean country value
def clean_country_value(country_value):
    if isinstance(country_value, str):
        country_value = country_value.strip()
        if "  " in country_value:
            parts = country_value.split("  ")
            parts = [p.strip() for p in parts if p.strip() != ""]
            if parts:
                return parts[-1]
            else:
                return ''
        return country_value
    return country_value

# Match data format function
def match_data_format(new_data, existing_data):
    existing_headers = list(existing_data[0].keys()) if existing_data else []
    for item in new_data:
        for header in existing_headers:
            if header not in item:
                item[header] = ""
    return new_data

# Process country data
def process_country_data():
    nocs_data = read_csv(nocs_path)
    country_data = read_csv(country_path)
    nocs_subset = [{'noc': item['code'], 'country': item['country']} for item in nocs_data]
    combined_data = nocs_subset + country_data
    unique_combined_data = []
    unique_set = set()
    for item in combined_data:
        item_tuple = (item['noc'], item['country'])
        if item_tuple not in unique_set and item['noc']:
            unique_combined_data.append(item)
            unique_set.add(item_tuple)
    # Write to new_olympics_country.csv
    headers = ['noc', 'country']
    write_csv(new_country_path, unique_combined_data, headers)
#------------------------------------
# Process athlete bio data
def process_athlete_bio():
    # Process existing athlete data
    existing_athletes = read_csv(existing_athletes_path)
    for record in existing_athletes:
        if 'birth_date' in record:
            record['born'] = record.pop('birth_date')
        record['born'] = convert_date(record.get('born', ''))

    # Process new athlete data from Paris source
    raw_data = read_csv(athlete_path)
    for record in raw_data:
        record['country'] = clean_country_value(record.get('country', ''))
        if 'birth_date' in record:
            record['born'] = record.pop('birth_date')
        record['born'] = convert_date(record.get('born', ''))

    # Combine country NOC mappings from new_country_path
    country_data = read_csv(new_country_path)
    country_noc_mapping = {item['country']: item['noc'] for item in country_data}

    # Map country NOCs to athlete data
    for record in raw_data + existing_athletes:
        country = record.get('country', '').strip()
        country_noc = country_noc_mapping.get(country, '')
        record['country_noc'] = country_noc

    key_fields = ['name', 'born']
    new_records = remove_duplicates(raw_data, existing_athletes, key_fields)
    new_records = assign_athlete_ids(new_records, existing_athletes)
    combined_athletes = existing_athletes + new_records

    columns_order = [
        'athlete_id', 'name', 'sex', 'born', 'height', 'weight',
        'country', 'country_noc'
    ]
    write_csv(output_athletes_path, combined_athletes, columns_order)

# Process athlete event results
def process_athlete_event_results():
    main_athlete_event_results = read_csv(athlete_event_results_path)
    paris_athlete_event_results = read_csv(paris_athlete_event_results_path)

    key_fields = ['athlete_id', 'event_id']
    unique_paris_athlete_event_results = remove_duplicates(
        paris_athlete_event_results, main_athlete_event_results, key_fields
    )

    unique_paris_athlete_event_results = match_data_format(
        unique_paris_athlete_event_results, main_athlete_event_results
    )

    id_field = 'result_id'
    unique_paris_athlete_event_results = assign_unique_ids(
        unique_paris_athlete_event_results, main_athlete_event_results, id_field
    )

    # Read athlete bio data to get 'born' dates
    athlete_bio = read_csv(output_athletes_path)
    athlete_to_born = {
        athlete['athlete_id']: athlete.get('born', '')
        for athlete in athlete_bio
    }

    # Add age for Paris data
    for record in unique_paris_athlete_event_results:
        athlete_id = record.get('athlete_id', '')
        born = athlete_to_born.get(athlete_id, '').strip()
        edition = record.get('edition', '').strip()
        age = calculate_age(born, edition)
        record['age'] = str(age) if age != '' else ''

    # Add age for existing data
    for record in main_athlete_event_results:
        athlete_id = record.get('athlete_id', '')
        born = athlete_to_born.get(athlete_id, '').strip()
        edition = record.get('edition', '').strip()
        age = calculate_age(born, edition)
        record['age'] = str(age) if age != '' else ''

    # Combine datasets
    combined_athlete_event_results = main_athlete_event_results + unique_paris_athlete_event_results

    # Ensure 'age' is included in headers
    headers = list(combined_athlete_event_results[0].keys()) if combined_athlete_event_results else []
    if 'age' not in headers:
        headers.append('age')

    write_csv(new_athlete_event_results_path, combined_athlete_event_results, headers)

# Process games data
def process_games():
    main_games = read_csv(games_path)
    paris_games = read_csv(paris_games_path)

    key_fields = ['edition']
    unique_paris_games = remove_duplicates(paris_games, main_games, key_fields)

    unique_paris_games = match_data_format(unique_paris_games, main_games)

    id_field = 'edition_id'
    unique_paris_games = assign_unique_ids(unique_paris_games, main_games, id_field)

    combined_games = main_games + unique_paris_games

    headers = list(combined_games[0].keys()) if combined_games else []
    write_csv(new_games_path, combined_games, headers)

# Generate medal tally
def generate_medal_tally():
    athlete_event_results = read_csv(new_athlete_event_results_path)
    # Use new_olympics_country.csv for NOC to country mapping
    country_data = read_csv(new_country_path)
    noc_code_to_country = {item['noc']: item['country'] for item in country_data}

    medal_tally = {}
    for record in athlete_event_results:
        edition = record.get('edition', '').strip()
        edition_id = record.get('edition_id', '').strip()
        country_noc = record.get('country_noc', '').strip()

        # Map the country NOC to the country name using the new country mapping
        country = noc_code_to_country.get(country_noc, 'Unknown').strip()

        medal = record.get('medal', '').strip()
        key = (edition, edition_id, country, country_noc)
        if key not in medal_tally:
            medal_tally[key] = {
                'number_of_athletes': 0,
                'number_of_gold_medals': 0,
                'number_of_silver_medals': 0,
                'number_of_bronze_medals': 0,
                'total_number_of_medals': 0
            }
        medal_tally[key]['number_of_athletes'] += 1
        if medal == 'Gold':
            medal_tally[key]['number_of_gold_medals'] += 1
        elif medal == 'Silver':
            medal_tally[key]['number_of_silver_medals'] += 1
        elif medal == 'Bronze':
            medal_tally[key]['number_of_bronze_medals'] += 1
        if medal in ['Gold', 'Silver', 'Bronze']:
            medal_tally[key]['total_number_of_medals'] += 1

    result_data = []
    for key, stats in medal_tally.items():
        edition, edition_id, country, country_noc = key
        result_data.append({
            'edition': edition,
            'edition_id': edition_id,
            'Country': country,
            'Country NOC': country_noc,
            'number of athletes sent by that country': stats['number_of_athletes'],
            'number of gold medals': stats['number_of_gold_medals'],
            'number of silver medals': stats['number_of_silver_medals'],
            'number of bronze medals': stats['number_of_bronze_medals'],
            'total number of medals': stats['total_number_of_medals']
        })

    headers = [
        'edition', 'edition_id', 'Country', 'Country NOC',
        'number of athletes sent by that country', 'number of gold medals',
        'number of silver medals', 'number of bronze medals', 'total number of medals'
    ]
    write_csv(medal_tally_path, result_data, headers)

# Main function
def main():
    # Start timing
    start_time = time.perf_counter()

    # Process country data
    process_country_data()

    # Process athlete bio data
    process_athlete_bio()

    # Process athlete event results
    process_athlete_event_results()

    # Process games data
    process_games()

    # Generate medal tally with corrected country information
    generate_medal_tally()

    # End timing
    end_time = time.perf_counter()
    total_time = end_time - start_time
    print(f"\nTotal execution time: {total_time:.2f} seconds")

if __name__ == "__main__":
    main()
